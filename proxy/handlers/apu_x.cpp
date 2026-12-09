// R2: C++ port of proxy/crates/rtc-proxy/src/typed_apu.rs (APU heap arena +
// AcpHal object + ACP->XApu bridge client).
#include "proxy/handlers/apu_x.h"

#include "proxy/typed_common.h"

#include <windows.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#ifdef S_OK
#undef S_OK
#endif
#ifdef E_INVALIDARG
#undef E_INVALIDARG
#endif
#ifdef E_NOTIMPL
#undef E_NOTIMPL
#endif
#ifdef E_POINTER
#undef E_POINTER
#endif
#ifdef E_OUTOFMEMORY
#undef E_OUTOFMEMORY
#endif

namespace proxy::apu {
namespace {

} // namespace

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr i32 kEInvalidArg = static_cast<i32>(0x80070057u);
inline constexpr i32 kEOutOfMemory = static_cast<i32>(0x8007000Eu);

inline constexpr u32 kGuard = 0x10000;
inline constexpr u32 kDefaultNoncached = 1u << 20;
inline constexpr usize kPage = 0x1000;
inline constexpr u32 kMemReserve = 0x2000;
inline constexpr u32 kMemCommit = 0x1000;
inline constexpr u32 kPageReadwrite = 0x04;
inline constexpr u32 kShapeAlign = 64;

bool bridge_on() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_APU_ACP_XAPU_BRIDGE");
    return v && *v == "1";
  }();
  return on;
}
bool acp_trace_on() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_ACP_TRACE");
    return v && *v == "1";
  }();
  return on;
}

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }
std::string fmt_counts(const u32* counts, usize n) {
  std::string out = "[";
  for (usize i = 0; i < n; ++i) {
    if (i != 0) out += ", ";
    out += std::to_string(counts[i]);
  }
  return out + "]";
}
std::string fmt_hex_bytes(const std::vector<u8>& b) { return proxy::typed::hex(b.data(), b.size()); }

struct Heap {
  usize base = 0;
  Arena cached;
  Arena noncached;
  std::optional<std::vector<std::pair<u32, u32>>> shape;
  u32 declared_noncached = 0;
};

std::mutex g_heap_mutex;
std::optional<Heap> g_heap;

bool commit(usize base, u32 off, u32 size) noexcept {
  const usize start = base + off;
  const usize cstart = start & ~(kPage - 1);
  const usize end = start + size;
  const usize cend = (end + kPage - 1) & ~(kPage - 1);
  return VirtualAlloc(reinterpret_cast<void*>(cstart), cend - cstart, kMemCommit, kPageReadwrite) != nullptr;
}

bool valid_alignment(u32 alignment) noexcept {
  return alignment >= 4 && (alignment & (alignment - 1)) == 0;
}

Arena::Arena(u32 start, u32 end) {
  if (end > start) free_.emplace_back(start, end - start);
}

std::optional<u32> Arena::alloc(u32 size, u32 align) {
  if (size == 0 || align == 0 || (align & (align - 1)) != 0) return std::nullopt;
  for (usize i = 0; i < free_.size(); ++i) {
    const auto [off, len] = free_[i];
    const u64 aligned = (static_cast<u64>(off) + align - 1) & ~(static_cast<u64>(align) - 1);
    const u32 pad = static_cast<u32>(aligned - off);
    const u64 total = static_cast<u64>(pad) + size;
    if (len >= total) {
      free_.erase(free_.begin() + static_cast<long>(i));
      if (pad > 0) free_.emplace_back(off, pad);
      const u32 after = static_cast<u32>(aligned) + size;
      if (after < off + len) free_.emplace_back(after, off + len - after);
      std::sort(free_.begin(), free_.end());
      allocs_[static_cast<u32>(aligned)] = size;
      return static_cast<u32>(aligned);
    }
  }
  return std::nullopt;
}

bool Arena::free(u32 off) {
  const auto it = allocs_.find(off);
  if (it == allocs_.end()) return false;
  const u32 size = it->second;
  allocs_.erase(it);
  free_.emplace_back(off, size);
  std::sort(free_.begin(), free_.end());
  std::vector<std::pair<u32, u32>> merged;
  for (const auto [o, l] : free_) {
    if (!merged.empty() && merged.back().first + merged.back().second == o) {
      merged.back().second += l;
    } else {
      merged.emplace_back(o, l);
    }
  }
  free_ = std::move(merged);
  return true;
}

bool Arena::owns(u32 off) const noexcept { return allocs_.count(off) != 0; }

u32 Arena::bytes_in_use() const noexcept {
  u32 sum = 0;
  for (const auto& [off, size] : allocs_) {
    (void)off;
    sum += size;
  }
  return sum;
}

u32 round64k(u32 v) noexcept { return (v + 0xFFFFu) & ~0xFFFFu; }

// ---------- ACP blackbox (P-0029) ----------
struct AcpCommand {
  u32 typ = 0;
  u64 id = 0;
  u32 frame = 0;
  u32 notification = 0;
  std::vector<u8> payload;
};

std::mutex g_blackbox_mutex;
std::vector<AcpCommand> g_blackbox;
std::atomic<u32> g_acp_spin{0};
std::atomic<u32> g_acp_submits{0};
std::mutex g_unmapped_mutex;
std::vector<std::tuple<u32, u64, u32>> g_unmapped;

void acp_blackbox_flush(const char* tag) {
  {
    std::lock_guard<std::mutex> lock(g_blackbox_mutex);
    for (const AcpCommand& c : g_blackbox) {
      proxy::typed::trace(std::string("ACPBB ") + tag + " type=" + std::to_string(c.typ) +
                          " id=" + fmt_hex(c.id) + " frame=" + std::to_string(c.frame) +
                          " notif=" + fmt_hex(c.notification) + " payload=" + fmt_hex_bytes(c.payload));
    }
    proxy::typed::trace(std::string("ACPBB ") + tag + " total=" + std::to_string(g_blackbox.size()) +
                        " spin=" + std::to_string(g_acp_spin.load(std::memory_order_relaxed)));
  }
  std::lock_guard<std::mutex> lock(g_unmapped_mutex);
  proxy::typed::trace(std::string("ACPBB ") + tag + " unmapped_total=" + std::to_string(g_unmapped.size()));
  usize shown = 0;
  for (auto it = g_unmapped.rbegin(); it != g_unmapped.rend() && shown < 16; ++it, ++shown) {
    proxy::typed::trace(std::string("ACPBB ") + tag + " UNMAPPED notif=" + fmt_hex(std::get<0>(*it)) +
                        " id=" + fmt_hex(std::get<1>(*it)) + " frame=" + std::to_string(std::get<2>(*it)));
  }
}

} // namespace proxy::apu

namespace {

using namespace proxy::apu;

struct AcpHalObj {
  const usize* vtbl;
  std::atomic<u32> connected;
};

i32 acphal_connect_impl(void* this_, u32 num_commands, u32 num_messages) {
  if (this_ == nullptr || num_commands == 0) return kEInvalidArg;
  auto* obj = reinterpret_cast<AcpHalObj*>(this_);
  obj->connected.store(1, std::memory_order_relaxed);
  proxy::typed::trace("AcpHal::Connect numCommands=" + std::to_string(num_commands) +
                      " numMessages=" + std::to_string(num_messages) +
                      " -> S_OK (DIAG queues, no decoder)");
  return kSOK;
}
i32 acphal_disconnect_impl(void* this_) {
  if (this_ == nullptr) return kEPointer;
  auto* obj = reinterpret_cast<AcpHalObj*>(this_);
  const u32 was = obj->connected.exchange(0, std::memory_order_relaxed);
  proxy::typed::trace("AcpHal::Disconnect connected=" + std::to_string(was) + " -> S_OK");
  return kSOK;
}

std::atomic<usize> g_bridge_owe{0};
using OweFn = u32 (*)(u32);
std::optional<OweFn> bridge_owe() noexcept {
  const usize c = g_bridge_owe.load(std::memory_order_relaxed);
  if (c == static_cast<usize>(-1)) return std::nullopt;
  if (c != 0) return reinterpret_cast<OweFn>(c);
  usize found = 0;
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
  if (snap != nullptr && snap != INVALID_HANDLE_VALUE) {
    MODULEENTRY32W e{};
    e.dwSize = sizeof(e);
    BOOL ok = Module32FirstW(snap, &e);
    while (ok) {
      FARPROC p = GetProcAddress(e.hModule, "rtc_xapu_bridge_owe");
      if (p != nullptr) {
        found = reinterpret_cast<usize>(p);
        break;
      }
      ok = Module32NextW(snap, &e);
    }
    CloseHandle(snap);
  }
  g_bridge_owe.store(found == 0 ? static_cast<usize>(-1) : found, std::memory_order_relaxed);
  if (found == 0) return std::nullopt;
  return reinterpret_cast<OweFn>(found);
}

i32 acphal_submit_impl(void* this_, u32 command, u64 command_id, u32 audio_frame, const void* data,
                       u32 notification) {
  const bool connected =
      this_ != nullptr && reinterpret_cast<AcpHalObj*>(this_)->connected.load(std::memory_order_relaxed) != 0;
  if (proxy::typed::apu_nullcodec() && connected) {
    std::vector<u8> payload;
    if (data != nullptr) payload = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(data), 128);
    {
      std::lock_guard<std::mutex> lock(g_blackbox_mutex);
      if (g_blackbox.size() < 1024) {
        g_blackbox.push_back(AcpCommand{command, command_id, audio_frame, notification, payload});
      } else {
        proxy::typed::trace("AcpHal::SubmitCommand BLACKBOX FULL cap=1024 type=" +
                            std::to_string(command) + " -> S_OK (dropped from log)");
      }
    }
    g_acp_spin.store(0, std::memory_order_relaxed);
    if (notification != 0) {
      void* va = rtc_typed_apu_map_apu_address(notification);
      if (va != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(va), 4) >= 4) {
        const u32 one = 1;
        std::memcpy(va, &one, 4);
        proxy::typed::trace("AcpHal::SubmitCommand notif=" + fmt_hex(notification) +
                            " -> completion word set (DIAG dry)");
      } else {
        proxy::typed::trace("AcpHal::SubmitCommand notif=" + fmt_hex(notification) +
                            " -> NOT an owned APU token (completion not written)");
        std::lock_guard<std::mutex> lock(g_unmapped_mutex);
        g_unmapped.emplace_back(notification, command_id, audio_frame);
      }
    }
    const u32 sn = g_acp_submits.fetch_add(1, std::memory_order_relaxed) + 1;
    if (acp_trace_on() && sn % 256 == 0) acp_blackbox_flush(("submit#" + std::to_string(sn)).c_str());
    proxy::typed::trace("AcpHal::SubmitCommand type=" + std::to_string(command) +
                        " id=" + fmt_hex(command_id) + " frame=" + fmt_hex(audio_frame) +
                        " notif=" + fmt_hex(notification) + " data=" + fmt_hex_bytes(payload) +
                        " -> S_OK (NULLCODEC DIAG sink, NO decode, NO message)");
    if (bridge_on()) {
      if (const auto owe = bridge_owe()) (*owe)(1);
    }
    return kSOK;
  }
  proxy::typed::trace("AcpHal::SubmitCommand type=" + std::to_string(command) +
                      " id=" + fmt_hex(command_id) + " frame=" + fmt_hex(audio_frame) +
                      " notif=" + fmt_hex(notification) + " connected=" + (connected ? "true" : "false") +
                      " -> E_NOTIMPL (decode not emulated)");
  return kENotImpl;
}

bool acphal_pop_message_impl(void*, void*) {
  const u32 n = g_acp_spin.fetch_add(1, std::memory_order_relaxed) + 1;
  if (n == 1000 || n == 10000 || n == 100000 || n == 1000000) {
    proxy::typed::trace("AcpHal::PopMessage SPIN count=" + std::to_string(n) +
                        " no messages produced -> probable HANG (title waits for a message)");
  }
  return false;
}
u32 acphal_num_messages_impl(void*) {
  const u32 n = g_acp_spin.fetch_add(1, std::memory_order_relaxed) + 1;
  if (n == 1000 || n == 10000 || n == 100000 || n == 1000000) {
    proxy::typed::trace("AcpHal::GetNumMessages SPIN count=" + std::to_string(n) + " -> probable HANG");
  }
  return 0;
}
void acphal_release_impl(void* this_) {
  if (this_ == nullptr) return;
  delete reinterpret_cast<AcpHalObj*>(this_);
  proxy::typed::trace("AcpHal::Release object freed");
}

const std::array<usize, 6> kAcphalVtbl = {
    reinterpret_cast<usize>(&acphal_connect_impl), reinterpret_cast<usize>(&acphal_disconnect_impl),
    reinterpret_cast<usize>(&acphal_submit_impl),  reinterpret_cast<usize>(&acphal_pop_message_impl),
    reinterpret_cast<usize>(&acphal_num_messages_impl), reinterpret_cast<usize>(&acphal_release_impl)};

} // namespace

extern "C" proxy::apu::i32 rtc_typed_apu_create_heap(proxy::apu::u32 cached, proxy::apu::u32 noncached_in) {
  using namespace proxy::apu;
  proxy::typed::ensure_init();
  const u32 noncached = noncached_in == 0 ? kDefaultNoncached : noncached_in;
  if (!proxy::typed::apu_bridge_enabled()) {
    proxy::typed::trace("ApuCreateHeap cached=" + fmt_hex(cached) + " noncached=" + fmt_hex(noncached) +
                        " -> E_NOTIMPL (RTC_APU off)");
    return kENotImpl;
  }
  if (cached == 0) return kEInvalidArg;
  const u32 req_cached = cached;
  const u32 req_noncached = noncached;
  const u32 cached_r = round64k(cached);
  const u32 noncached_r = round64k(noncached);
  const u64 total = static_cast<u64>(kGuard) + cached_r + noncached_r;
  if (total > 0xFFFFFFFFull) {
    proxy::typed::trace("ApuCreateHeap cached=" + fmt_hex(cached_r) + " noncached=" + fmt_hex(noncached_r) +
                        " -> E_INVALIDARG (token space)");
    return kEInvalidArg;
  }
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (g_heap.has_value()) return APU_E_HEAP_ALREADY_ALLOCATED;
  void* base = VirtualAlloc(nullptr, static_cast<usize>(total), kMemReserve, kPageReadwrite);
  if (base == nullptr) {
    proxy::typed::trace("ApuCreateHeap cached=" + fmt_hex(cached_r) + " noncached=" + fmt_hex(noncached_r) +
                        " -> E_OUTOFMEMORY (reserve " + fmt_hex(total) + ")");
    return kEOutOfMemory;
  }
  const u32 cached_end = kGuard + cached_r;
  Heap heap;
  heap.base = reinterpret_cast<usize>(base);
  heap.cached = Arena(kGuard, cached_end);
  heap.noncached = Arena(cached_end, cached_end + noncached_r);
  heap.declared_noncached = req_noncached;
  g_heap = std::move(heap);
  proxy::typed::trace("ApuCreateHeap req=" + fmt_hex(req_cached) + "/" + fmt_hex(req_noncached) +
                      " rounded=" + fmt_hex(cached_r) + "/" + fmt_hex(noncached_r) +
                      " -> base=" + fmt_ptr(base) + " cached_arena=[" + fmt_hex(kGuard) + "," +
                      fmt_hex(cached_end) + ") noncached_arena=[" + fmt_hex(cached_end) + "," +
                      fmt_hex(cached_end + noncached_r) +
                      ") S_OK (DIAG silent-audio, real VirtualAlloc, 64K HYPOTHESIS)");
  return kSOK;
}

extern "C" proxy::apu::i32 rtc_typed_apu_alloc(void** va_out, proxy::apu::u32* pa_out, proxy::apu::u32 size,
                                               proxy::apu::u32 alignment, proxy::apu::u32 flags) {
  using namespace proxy::apu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return kENotImpl;
  if (va_out == nullptr) return kEPointer;
  *va_out = nullptr;
  if (pa_out != nullptr) *pa_out = 0;
  if (size == 0 || !valid_alignment(alignment) || (flags != APU_ALLOC_CACHED && flags != APU_ALLOC_NONCACHED)) {
    proxy::typed::trace("ApuAlloc size=" + fmt_hex(size) + " align=" + std::to_string(alignment) +
                        " flags=" + fmt_hex(flags) + " -> E_INVALIDARG");
    return kEInvalidArg;
  }
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) {
    proxy::typed::trace("ApuAlloc -> APU_E_HEAP_NOT_ALLOCATED");
    return APU_E_HEAP_NOT_ALLOCATED;
  }
  Heap& heap = *g_heap;
  Arena& arena = flags == APU_ALLOC_NONCACHED ? heap.noncached : heap.cached;
  const auto off = arena.alloc(size, alignment);
  if (!off) {
    proxy::typed::trace("ApuAlloc size=" + fmt_hex(size) + " align=" + std::to_string(alignment) +
                        " flags=" + fmt_hex(flags) + " -> E_OUTOFMEMORY (arena)");
    return kEOutOfMemory;
  }
  if (!commit(heap.base, *off, size)) {
    arena.free(*off);
    proxy::typed::trace("ApuAlloc size=" + fmt_hex(size) + " align=" + std::to_string(alignment) +
                        " flags=" + fmt_hex(flags) + " off=" + fmt_hex(*off) + " -> E_OUTOFMEMORY (commit)");
    return kEOutOfMemory;
  }
  void* va = reinterpret_cast<void*>(heap.base + *off);
  *va_out = va;
  if (pa_out != nullptr) *pa_out = *off;
  if (flags == APU_ALLOC_NONCACHED && heap.noncached.bytes_in_use() > heap.declared_noncached) {
    proxy::typed::trace("ApuAlloc OVERFLOW noncached in_use=" + fmt_hex(heap.noncached.bytes_in_use()) +
                        " > declared=" + fmt_hex(heap.declared_noncached) +
                        " (covered by 64K rounding; MEASURE the console granularity)");
  }
  proxy::typed::trace("ApuAlloc size=" + fmt_hex(size) + " align=" + std::to_string(alignment) +
                      " flags=" + fmt_hex(flags) + " -> va=" + fmt_ptr(va) + " token=" + fmt_hex(*off) +
                      " pa_out=" + (pa_out == nullptr ? "null" : "written") + " S_OK");
  return kSOK;
}

extern "C" void rtc_typed_apu_free(void* va) {
  using namespace proxy::apu;
  if (!proxy::typed::apu_bridge_enabled() || va == nullptr) return;
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) return;
  Heap& heap = *g_heap;
  const u32 off = static_cast<u32>(reinterpret_cast<usize>(va) - heap.base);
  const bool freed = heap.cached.free(off) || heap.noncached.free(off);
  proxy::typed::trace("ApuFree va=" + fmt_ptr(va) + " token=" + fmt_hex(off) +
                      " freed=" + (freed ? "true" : "false"));
}

extern "C" proxy::apu::u32 rtc_typed_apu_map_virtual_address(const void* va) {
  using namespace proxy::apu;
  if (!proxy::typed::apu_bridge_enabled() || va == nullptr) return 0;
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) return 0;
  const u32 off = static_cast<u32>(reinterpret_cast<usize>(va) - g_heap->base);
  return (g_heap->cached.owns(off) || g_heap->noncached.owns(off)) ? off : 0;
}

extern "C" void* rtc_typed_apu_map_apu_address(proxy::apu::u32 token) {
  using namespace proxy::apu;
  if (!proxy::typed::apu_bridge_enabled() || token == 0) return nullptr;
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) return nullptr;
  if (g_heap->cached.owns(token) || g_heap->noncached.owns(token)) {
    return reinterpret_cast<void*>(g_heap->base + token);
  }
  return nullptr;
}

extern "C" bool rtc_typed_apu_is_virtual_address_valid(const void* va, proxy::apu::u32 alignment) {
  using namespace proxy::apu;
  if (!proxy::typed::apu_bridge_enabled() || va == nullptr || alignment == 0 ||
      (alignment & (alignment - 1)) != 0)
    return false;
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) return false;
  const u32 off = static_cast<u32>(reinterpret_cast<usize>(va) - g_heap->base);
  const bool owned = g_heap->cached.owns(off) || g_heap->noncached.owns(off);
  if (owned && off % alignment != 0) {
    proxy::typed::trace("ApuIsVirtualAddressValid token=" + fmt_hex(off) +
                        " align=" + std::to_string(alignment) + " -> false (token alignment)");
  }
  return owned && off % alignment == 0;
}

extern "C" proxy::apu::i32 rtc_typed_acphal_allocate_shape_contexts(void* ctx) {
  using namespace proxy::apu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) {
    proxy::typed::trace("AcpHalAllocateShapeContexts ctx=" + fmt_ptr(ctx) + " -> E_NOTIMPL (RTC_APU off)");
    return kENotImpl;
  }
  if (ctx == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(ctx), SHAPE_CONTEXTS_BYTES) <
                           SHAPE_CONTEXTS_BYTES)
    return kEInvalidArg;
  const std::vector<u8> bytes =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(ctx), SHAPE_CONTEXTS_BYTES);
  u32 counts[6];
  for (int i = 0; i < 6; ++i) std::memcpy(&counts[i], bytes.data() + i * 4, 4);
  if (counts[0] != 0 || counts[5] != 0) {
    if (counts[0] != counts[4] + counts[5]) {
      proxy::typed::trace("AcpHalAllocateShapeContexts counts=" + fmt_counts(counts, 6) +
                          " -> E_INVALIDARG (src != xma+pcm)");
      return kEInvalidArg;
    }
  }
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) {
    proxy::typed::trace("AcpHalAllocateShapeContexts -> APU_E_HEAP_NOT_ALLOCATED");
    return APU_E_HEAP_NOT_ALLOCATED;
  }
  if (g_heap->shape.has_value()) return ACP_E_ALREADY_ALLOCATED;
  struct PlanItem {
    usize i;
    u32 off;
    u32 size;
  };
  std::vector<PlanItem> plan;
  for (int i = 0; i < 6; ++i) {
    if (counts[i] == 0) continue;
    const u64 sz = static_cast<u64>(counts[i]) * SHAPE_ELEMENT[static_cast<usize>(i)];
    if (sz > 0xFFFFFFFFull) return kEInvalidArg;
    const u32 size = static_cast<u32>(sz);
    const auto off = g_heap->noncached.alloc(size, kShapeAlign);
    if (!off) {
      for (const auto& p : plan) g_heap->noncached.free(p.off);
      proxy::typed::trace("AcpHalAllocateShapeContexts counts=" + fmt_counts(counts, 6) +
                          " -> E_OUTOFMEMORY at array " + std::to_string(i));
      return kEOutOfMemory;
    }
    if (!commit(g_heap->base, *off, size)) {
      g_heap->noncached.free(*off);
      for (const auto& p : plan) g_heap->noncached.free(p.off);
      return kEOutOfMemory;
    }
    plan.push_back(PlanItem{static_cast<usize>(i), *off, size});
  }
  for (const PlanItem& p : plan) {
    const u64 va = g_heap->base + p.off;
    std::memcpy(static_cast<u8*>(ctx) + SHAPE_PTR_OFF + p.i * 8, &va, 8);
    std::memcpy(static_cast<u8*>(ctx) + SHAPE_TOKEN_OFF + p.i * 4, &p.off, 4);
  }
  const u32 in_use = g_heap->noncached.bytes_in_use();
  std::vector<std::pair<u32, u32>> shape;
  for (const PlanItem& p : plan) shape.emplace_back(p.off, p.size);
  g_heap->shape = std::move(shape);
  proxy::typed::trace("AcpHalAllocateShapeContexts counts=" + fmt_counts(counts, 6) +
                      " arrays=" + std::to_string(plan.size()) + " noncached_in_use=" + fmt_hex(in_use) +
                      " -> S_OK (base=" + fmt_hex(g_heap->base) + ")");
  return kSOK;
}

extern "C" proxy::apu::i32 rtc_typed_acphal_release_shape_contexts() {
  using namespace proxy::apu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return kENotImpl;
  std::lock_guard<std::mutex> guard(g_heap_mutex);
  if (!g_heap) return APU_E_HEAP_NOT_ALLOCATED;
  if (!g_heap->shape) return ACP_E_NOT_ALLOCATED;
  const auto plan = std::move(*g_heap->shape);
  g_heap->shape.reset();
  for (const auto& [off, size] : plan) {
    (void)size;
    g_heap->noncached.free(off);
  }
  proxy::typed::trace("AcpHalReleaseShapeContexts arrays=" + std::to_string(plan.size()) + " -> S_OK");
  return kSOK;
}

extern "C" proxy::apu::i32 rtc_typed_acphal_create(void** out) {
  using namespace proxy::apu;
  proxy::typed::ensure_init();
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  if (!proxy::typed::apu_bridge_enabled()) {
    proxy::typed::trace("AcpHalCreate out=" + fmt_ptr(out) + " -> E_NOTIMPL (RTC_APU off)");
    return kENotImpl;
  }
  auto* object = new AcpHalObj();
  object->vtbl = kAcphalVtbl.data();
  object->connected.store(0, std::memory_order_relaxed);
  *out = object;
  proxy::typed::trace("AcpHalCreate out=" + fmt_ptr(out) + " -> object=" + fmt_ptr(object) +
                      " vtbl=" + fmt_ptr(kAcphalVtbl.data()) + " S_OK (DIAG IAcpHal)");
  return kSOK;
}
