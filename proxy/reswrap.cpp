// R2: C++ port of proxy/crates/rtc-proxy/src/reswrap.rs (J2 resource/heap
// vtable-pointer hook; identity-preserving).
#include "proxy/reswrap.h"

#include "proxy/devwrap_log.h"
#include "proxy/guid.h"
#include "proxy/heapwrap.h"
#include "proxy/typed_common.h"

#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace proxy::reswrap {

usize table_of(u32 kind) noexcept;

namespace {

inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr i32 kEFail = static_cast<i32>(0x80004005u);
inline constexpr usize kMaxSlots = 32;

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

// ---- this -> original vtable map (fixed table, linear probing, no deletes) ----
constexpr usize kMapN = 1u << 14;
struct MapSlot {
  std::atomic<usize> this_ptr{0};
  std::atomic<usize> orig{0};
};
std::array<MapSlot, kMapN> g_map;

usize map_start(usize this_) noexcept {
  return static_cast<usize>(((this_ >> 4) * 0x9E3779B97F4A7C15ull) >> 50) & (kMapN - 1);
}

void map_put(usize this_, usize orig) noexcept {
  usize i = map_start(this_);
  for (usize iter = 0; iter < kMapN; ++iter) {
    MapSlot& s = g_map[i];
    const usize cur = s.this_ptr.load(std::memory_order_relaxed);
    if (cur == this_) {
      s.orig.store(orig, std::memory_order_release);
      return;
    }
    if (cur == 0) {
      usize expected = 0;
      if (s.this_ptr.compare_exchange_strong(expected, this_, std::memory_order_release,
                                             std::memory_order_relaxed)) {
        s.orig.store(orig, std::memory_order_release);
        return;
      }
    }
    i = (i + 1) & (kMapN - 1);
  }
}

usize map_get(usize this_) noexcept {
  usize i = map_start(this_);
  for (usize iter = 0; iter < kMapN; ++iter) {
    MapSlot& s = g_map[i];
    const usize cur = s.this_ptr.load(std::memory_order_acquire);
    if (cur == this_) return s.orig.load(std::memory_order_acquire);
    if (cur == 0) return 0;
    i = (i + 1) & (kMapN - 1);
  }
  return 0;
}

const usize* orig_of(void* this_) noexcept {
  const usize o = map_get(reinterpret_cast<usize>(this_));
  if (o == 0) {
    static std::atomic<u32> once{0};
    if (once.exchange(1, std::memory_order_relaxed) == 0) {
      devwrap::log("RESWRAP no-orig this=" + fmt_ptr(this_) + " -> map miss, calls fail honestly");
    }
  }
  return reinterpret_cast<const usize*>(o);
}

// ---- J2 failure ring ----
constexpr usize kFrLen = 256;
constexpr usize kFrWords = 7;
struct FailRing {
  std::array<std::atomic<u64>, kFrLen * kFrWords> w{};
  std::atomic<u64> n{0};
};

FailRing& fr() {
  static FailRing* ring = [] {
    auto* r = new FailRing();
    for (auto& a : r->w) a.store(0, std::memory_order_relaxed);
    return r;
  }();
  return *ring;
}

void fr_note(u32 kind, u32 slot, usize ret, usize a0, usize a1, usize a2, usize a3) noexcept {
  FailRing& r = fr();
  const usize i = static_cast<usize>(r.n.fetch_add(1, std::memory_order_relaxed)) % kFrLen;
  const usize b = i * kFrWords;
  r.w[b].store((static_cast<u64>(kind) << 32) | slot, std::memory_order_relaxed);
  r.w[b + 1].store(ret, std::memory_order_relaxed);
  r.w[b + 2].store(a0, std::memory_order_relaxed);
  r.w[b + 3].store(a1, std::memory_order_relaxed);
  r.w[b + 4].store(a2, std::memory_order_relaxed);
  r.w[b + 5].store(a3, std::memory_order_relaxed);
  r.w[b + 6].store(typed::tick_ms(), std::memory_order_relaxed);
}

bool is_hresult_slot(u32 kind, u32 slot) noexcept {
  if (kind == KIND_RESOURCE) return slot == 8 || slot == 12 || slot == 13 || slot == 14;
  if (kind == KIND_HEAP) return slot == 10;
  return false;
}

const char* slot_name(u32 kind, u32 slot) noexcept {
  if (kind == KIND_RESOURCE && slot == 8) return "Map";
  if (kind == KIND_RESOURCE && slot == 12) return "WriteToSubresource";
  if (kind == KIND_RESOURCE && slot == 13) return "ReadFromSubresource";
  if (kind == KIND_RESOURCE && slot == 14) return "GetHeapProperties";
  if (kind == KIND_HEAP && slot == 10) return "GetProtectedResourceSession";
  return "?";
}

// table_of is declared at reswrap scope above (definition below).

u32 kind_of(void* this_) noexcept {
  if (this_ == nullptr) return 0;
  const usize vt = *reinterpret_cast<const usize*>(this_);
  return vt == table_of(KIND_HEAP) ? KIND_HEAP : KIND_RESOURCE;
}

void fail_note(u32 kind, u32 slot, usize ret, void* this_, usize a1, usize a2, usize a3) {
  if (is_hresult_slot(kind, slot) && (static_cast<u32>(ret) & 0x80000000u) != 0) {
    devwrap::log("RESWRAP INVALID t_ms=" + std::to_string(typed::tick_ms()) +
                 " kind=" + std::to_string(kind) + " slot=" + fmt_hex(slot) + " (" + slot_name(kind, slot) +
                 ") hr=" + fmt_hex(static_cast<u32>(ret)) + " this=" + fmt_ptr(this_) + " a=" +
                 fmt_hex(a1) + "," + fmt_hex(a2) + "," + fmt_hex(a3) +
                 " caller=" + heapwrap::caller_desc());
  }
}

i32 w_qi(void* this_, const Guid* riid, void** out) {
  if (out == nullptr || riid == nullptr) return kEPointer;
  *out = nullptr;
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return kEFail;
  const auto f = reinterpret_cast<i32 (*)(void*, const Guid*, void**)>(orig[0]);
  const i32 hr = f(this_, riid, out);
  const Guid g = *riid;
  fr_note(kind_of(this_), 0, static_cast<usize>(static_cast<u32>(hr)), reinterpret_cast<usize>(this_), g.d1,
          g.d2, 0);
  return hr;
}
u32 w_addref(void* this_) noexcept {
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return 0;
  return reinterpret_cast<u32 (*)(void*)>(orig[1])(this_);
}
u32 w_release(void* this_) noexcept {
  if (this_ == nullptr) return 0;
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return 0;
  return reinterpret_cast<u32 (*)(void*)>(orig[2])(this_);
}

template <usize Slot>
usize fwd3(void* this_, usize a1, usize a2, usize a3) {
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return static_cast<usize>(static_cast<u32>(kEFail));
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(kind_of(this_), static_cast<u32>(Slot)),
                        reinterpret_cast<usize>(this_), a1, a2, a3);
  const auto f = reinterpret_cast<usize (*)(void*, usize, usize, usize)>(orig[Slot]);
  const usize ret = f(this_, a1, a2, a3);
  fr_note(kind_of(this_), static_cast<u32>(Slot), ret, reinterpret_cast<usize>(this_), a1, a2, a3);
  fail_note(kind_of(this_), static_cast<u32>(Slot), ret, this_, a1, a2, a3);
  return ret;
}

i32 w_write_to_subresource(void* this_, u32 subresource, const void* dst_box, const void* src_data,
                           u32 src_row_pitch, u32 src_depth_pitch) {
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return kEFail;
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(KIND_RESOURCE, 12), reinterpret_cast<usize>(this_),
                        subresource, reinterpret_cast<usize>(dst_box), reinterpret_cast<usize>(src_data));
  const auto f = reinterpret_cast<i32 (*)(void*, u32, const void*, const void*, u32, u32)>(orig[12]);
  const i32 hr = f(this_, subresource, dst_box, src_data, src_row_pitch, src_depth_pitch);
  fr_note(KIND_RESOURCE, 12, static_cast<usize>(static_cast<u32>(hr)), reinterpret_cast<usize>(this_),
          subresource, src_row_pitch, src_depth_pitch);
  if (hr < 0) {
    devwrap::log("RESWRAP INVALID t_ms=" + std::to_string(typed::tick_ms()) +
                 " kind=4 slot=0xc (WriteToSubresource) hr=" + fmt_hex(static_cast<u32>(hr)) +
                 " this=" + fmt_ptr(this_) + " sub=" + std::to_string(subresource) +
                 " box=" + fmt_ptr(dst_box) + " src=" + fmt_ptr(src_data) +
                 " row=" + std::to_string(src_row_pitch) + " depth=" + std::to_string(src_depth_pitch) +
                 " caller=" + heapwrap::caller_desc());
  }
  return hr;
}

i32 w_read_from_subresource(void* this_, void* dst_data, u32 dst_row_pitch, u32 dst_depth_pitch,
                            u32 src_subresource, const void* src_box) {
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return kEFail;
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(KIND_RESOURCE, 13), reinterpret_cast<usize>(this_),
                        reinterpret_cast<usize>(dst_data), dst_row_pitch, dst_depth_pitch);
  const auto f = reinterpret_cast<i32 (*)(void*, void*, u32, u32, u32, const void*)>(orig[13]);
  const i32 hr = f(this_, dst_data, dst_row_pitch, dst_depth_pitch, src_subresource, src_box);
  fr_note(KIND_RESOURCE, 13, static_cast<usize>(static_cast<u32>(hr)), reinterpret_cast<usize>(this_),
          reinterpret_cast<usize>(dst_data), dst_row_pitch, src_subresource);
  if (hr < 0) {
    devwrap::log("RESWRAP INVALID t_ms=" + std::to_string(typed::tick_ms()) +
                 " kind=4 slot=0xd (ReadFromSubresource) hr=" + fmt_hex(static_cast<u32>(hr)) +
                 " this=" + fmt_ptr(this_) + " dst=" + fmt_ptr(dst_data) +
                 " row=" + std::to_string(dst_row_pitch) + " depth=" + std::to_string(dst_depth_pitch) +
                 " sub=" + std::to_string(src_subresource) + " box=" + fmt_ptr(src_box) +
                 " caller=" + heapwrap::caller_desc());
  }
  return hr;
}

void w_placement_desc(u8* sret, void* this_) {
  const usize* orig = orig_of(this_);
  if (orig == nullptr) return;
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(KIND_RESOURCE, 15), reinterpret_cast<usize>(this_),
                        reinterpret_cast<usize>(sret), 0, 0);
  const auto f = reinterpret_cast<void (*)(void*, u8*)>(orig[10]);
  f(this_, sret);
  fr_note(KIND_RESOURCE, 15, 0, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(sret), 0, 0);
}

u32 w_validation_flags(void* this_) noexcept {
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(KIND_RESOURCE, 16), reinterpret_cast<usize>(this_), 0, 0, 0);
  return 0;
}
void w_set_validation_flags(void* this_, u32 flags) noexcept {
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(KIND_RESOURCE, 17), reinterpret_cast<usize>(this_), flags, 0,
                        0);
  fr_note(KIND_RESOURCE, 17, 0, reinterpret_cast<usize>(this_), flags, 0, 0);
}

usize w_high(void* this_, usize a1, usize a2, usize a3) {
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(kind_of(this_), 0xFF), reinterpret_cast<usize>(this_), a1,
                        a2, a3);
  devwrap::log("RESWRAP high kind=" + std::to_string(kind_of(this_)) + " this=" + fmt_ptr(this_) +
               " -> E_NOTIMPL (no console slot here)");
  return static_cast<usize>(static_cast<u32>(kENotImpl));
}

const std::array<usize, kMaxSlots>& build_table(u32 kind) {
  static const std::array<usize, kMaxSlots> res_table = [] {
    std::array<usize, kMaxSlots> a{};
    a.fill(reinterpret_cast<usize>(&w_high));
    a[0] = reinterpret_cast<usize>(&w_qi);
    a[1] = reinterpret_cast<usize>(&w_addref);
    a[2] = reinterpret_cast<usize>(&w_release);
    a[3] = reinterpret_cast<usize>(&fwd3<3>);
    a[4] = reinterpret_cast<usize>(&fwd3<4>);
    a[5] = reinterpret_cast<usize>(&fwd3<5>);
    a[6] = reinterpret_cast<usize>(&fwd3<6>);
    a[7] = reinterpret_cast<usize>(&fwd3<7>);
    a[8] = reinterpret_cast<usize>(&fwd3<8>);
    a[9] = reinterpret_cast<usize>(&fwd3<9>);
    a[10] = reinterpret_cast<usize>(&fwd3<10>);
    a[11] = reinterpret_cast<usize>(&fwd3<11>);
    a[12] = reinterpret_cast<usize>(&w_write_to_subresource);
    a[13] = reinterpret_cast<usize>(&w_read_from_subresource);
    a[14] = reinterpret_cast<usize>(&fwd3<14>);
    a[15] = reinterpret_cast<usize>(&w_placement_desc);
    a[16] = reinterpret_cast<usize>(&w_validation_flags);
    a[17] = reinterpret_cast<usize>(&w_set_validation_flags);
    return a;
  }();
  static const std::array<usize, kMaxSlots> heap_table = [] {
    std::array<usize, kMaxSlots> a{};
    a.fill(reinterpret_cast<usize>(&w_high));
    a[0] = reinterpret_cast<usize>(&w_qi);
    a[1] = reinterpret_cast<usize>(&w_addref);
    a[2] = reinterpret_cast<usize>(&w_release);
    a[3] = reinterpret_cast<usize>(&fwd3<3>);
    a[4] = reinterpret_cast<usize>(&fwd3<4>);
    a[5] = reinterpret_cast<usize>(&fwd3<5>);
    a[6] = reinterpret_cast<usize>(&fwd3<6>);
    a[7] = reinterpret_cast<usize>(&fwd3<7>);
    a[8] = reinterpret_cast<usize>(&fwd3<8>);
    a[9] = reinterpret_cast<usize>(&fwd3<9>);
    a[10] = reinterpret_cast<usize>(&fwd3<10>);
    return a;
  }();
  return kind == KIND_RESOURCE ? res_table : heap_table;
}

usize table_of_impl(u32 kind) noexcept { return reinterpret_cast<usize>(build_table(kind).data()); }

} // namespace

usize table_of(u32 kind) noexcept { return table_of_impl(kind); }

std::string fr_dump() {
  FailRing& r = fr();
  const usize total = static_cast<usize>(r.n.load(std::memory_order_relaxed));
  if (total == 0) {
    return "RESFR empty (no resource/heap call recorded)";
  }
  const usize start = total > kFrLen ? total - kFrLen : 0;
  std::string out = "RESFR count=" + std::to_string(total);
  for (usize k = start; k < total; ++k) {
    const usize b = (k % kFrLen) * kFrWords;
    const u64 ks = r.w[b].load(std::memory_order_relaxed);
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "\n RESFR kind=%llu slot=%s ret=%s a=%s,%s,%s,%s t=%llu",
                  static_cast<unsigned long long>(ks >> 32),
                  fmt_hex(ks & 0xFFFFFFFFull).c_str(),
                  fmt_hex(r.w[b + 1].load(std::memory_order_relaxed)).c_str(),
                  fmt_hex(r.w[b + 2].load(std::memory_order_relaxed)).c_str(),
                  fmt_hex(r.w[b + 3].load(std::memory_order_relaxed)).c_str(),
                  fmt_hex(r.w[b + 4].load(std::memory_order_relaxed)).c_str(),
                  fmt_hex(r.w[b + 5].load(std::memory_order_relaxed)).c_str(),
                  static_cast<unsigned long long>(r.w[b + 6].load(std::memory_order_relaxed)));
    out += buf;
  }
  return out;
}

bool enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DIAG_RES_WRAP");
    if (!v) return false;
    std::string_view s = *v;
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
    return s == "1";
  }();
  return on;
}

void wrap(void* real, u32 kind) {
  if (real == nullptr) return;
  const usize vt = table_of(kind);
  const usize cur = *reinterpret_cast<const usize*>(real);
  if (cur == vt) return;
  map_put(reinterpret_cast<usize>(real), cur);
  devwrap::log("RESWRAP hook kind=" + std::to_string(kind) + " this=" + fmt_ptr(real) +
               " vtbl=" + fmt_hex(cur) + " orig=" + fmt_hex(map_get(reinterpret_cast<usize>(real))));
  *reinterpret_cast<usize*>(real) = vt;
}

void wrap_out(void** out, u32 kind) {
  if (!enabled() || out == nullptr) return;
  void* p = *out;
  if (p == nullptr) return;
  wrap(p, kind);
}
} // namespace proxy::reswrap
