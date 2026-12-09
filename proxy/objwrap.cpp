// R2: C++ port of proxy/crates/rtc-proxy/src/objwrap.rs (object wrappers:
// list/queue/fence/allocator vtable translation with asm trampolines).
#include "proxy/objwrap.h"

#include "proxy/devwrap_log.h"
#include "proxy/typed_common.h"
#include "proxy/vt_audit.h"
#include "proxy/verify_ctx.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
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

extern "C" const void* const bridge_fwd_list_map_tbl[];
extern "C" const void* const bridge_fwd_list_console_tbl[];
extern "C" const void* const bridge_fwd_queue_tbl[];
extern "C" const void* const bridge_fwd_fence_tbl[];
extern "C" const void* const bridge_fwd_allocator_tbl[];
extern "C" const void* const bridge_high_list_tbl[];
extern "C" const void* const bridge_high_queue_tbl[];
extern "C" const void* const bridge_high_fence_tbl[];
extern "C" const void* const bridge_high_allocator_tbl[];
extern "C" void bop32_entry();
extern "C" void bop64_entry();
extern "C" core::usize bridge_last_ret;
extern "C" core::usize bridge_last_bop_ret;

extern "C" const short bridge_list_pc_map[proxy::objwrap::MAX_SLOTS] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 52, 53, 54, 55,
    28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 49, 50, 51, 56, 57, 58, -1, -1, 59, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, -1, -1, 77, 78,
    -1, 79, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

extern "C" core::usize bridge_last_ret = 0;
extern "C" core::usize bridge_last_bop_ret = 0;

namespace proxy::objwrap {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kENoInterface = static_cast<i32>(0x80004002u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr std::array<usize, 4> kHeaderPcSlots = {28, 19, 11, 9};

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }
std::string fmt_guid(const Guid& g) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "{%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x}", g.d1, g.d2, g.d3,
                g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
  return buf;
}

std::atomic<usize> g_logger{0};

void emit(std::string_view msg) {
  const usize h = g_logger.load(std::memory_order_relaxed);
  if (h != 0) reinterpret_cast<LoggerFn>(h)(std::string(msg).c_str());
  std::string b = "[objwrap] ";
  b.append(msg);
  b.push_back('\n');
  OutputDebugStringA(b.c_str());
}

bool readable_local(usize addr, usize len) noexcept {
  if (addr == 0 || len == 0) return false;
  if (len > static_cast<usize>(-1) - addr) return false;
  MEMORY_BASIC_INFORMATION mbi{};
  const usize got = VirtualQuery(reinterpret_cast<const void*>(addr), &mbi, sizeof(mbi));
  return got == sizeof(mbi) && mbi.State == MEM_COMMIT &&
         (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) == 0 &&
         addr + len <= reinterpret_cast<usize>(mbi.BaseAddress) + mbi.RegionSize;
}

bool is_executable_local(usize p) noexcept {
  if (p == 0) return false;
  MEMORY_BASIC_INFORMATION mbi{};
  const usize got = VirtualQuery(reinterpret_cast<const void*>(p), &mbi, sizeof(mbi));
  if (got == 0 || mbi.State != MEM_COMMIT) return false;
  return mbi.Protect == PAGE_EXECUTE || mbi.Protect == PAGE_EXECUTE_READ ||
         mbi.Protect == PAGE_EXECUTE_READWRITE || mbi.Protect == PAGE_EXECUTE_WRITECOPY;
}

bool list_trace() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DEV_LIST_TRACE");
    if (!v) return false;
    std::string_view s = *v;
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
    return s == "1";
  }();
  return on;
}

const Guid* accepted_guids(Kind kind, usize& n) noexcept {
  static const Guid queue_iids[] = {IID_PC_QUEUE};
  static const Guid fence_iids[] = {IID_PC_FENCE};
  static const Guid alloc_iids[] = {IID_PC_ALLOCATOR};
  switch (kind) {
    case Kind::List: n = LIST_IIDS.size(); return LIST_IIDS.data();
    case Kind::Queue: n = 1; return queue_iids;
    case Kind::Fence: n = 1; return fence_iids;
    case Kind::Allocator: n = 1; return alloc_iids;
  }
  n = 0;
  return nullptr;
}

struct KindTables {
  std::array<std::atomic<usize>, MAX_SLOTS> vtbl;
  std::atomic<usize> pc_slots{0};
  std::once_flag once;
  KindTables() {
    for (auto& a : vtbl) a.store(0, std::memory_order_relaxed);
  }
};
KindTables g_tables[4];

const void* const* fwd_table(Kind kind) noexcept {
  switch (kind) {
    case Kind::List: return bridge_fwd_list_map_tbl;
    case Kind::Queue: return bridge_fwd_queue_tbl;
    case Kind::Fence: return bridge_fwd_fence_tbl;
    case Kind::Allocator: return bridge_fwd_allocator_tbl;
  }
  return bridge_fwd_list_map_tbl;
}
const void* const* high_table(Kind kind) noexcept {
  switch (kind) {
    case Kind::List: return bridge_high_list_tbl;
    case Kind::Queue: return bridge_high_queue_tbl;
    case Kind::Fence: return bridge_high_fence_tbl;
    case Kind::Allocator: return bridge_high_allocator_tbl;
  }
  return bridge_high_list_tbl;
}

} // namespace

const char* kind_name(Kind k) noexcept {
  switch (k) {
    case Kind::List: return "LIST";
    case Kind::Queue: return "QUEUE";
    case Kind::Fence: return "FENCE";
    case Kind::Allocator: return "ALLOCATOR";
  }
  return "?";
}

std::optional<Kind> decode_kind(u32 v) noexcept {
  switch (v) {
    case 0: return Kind::List;
    case 1: return Kind::Queue;
    case 2: return Kind::Fence;
    case 3: return Kind::Allocator;
    default: return std::nullopt;
  }
}

void set_logger(LoggerFn f) noexcept {
  g_logger.store(reinterpret_cast<usize>(f), std::memory_order_relaxed);
}

bool cmdlist_layout() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DEV_CMDLIST_LAYOUT");
    return v && *v == "1";
  }();
  return on;
}

std::optional<usize> measure_exec_vtable(void* real) noexcept {
  if (real == nullptr) return std::nullopt;
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  if (vt == nullptr || !readable_local(reinterpret_cast<usize>(vt), MAX_SLOTS * 8)) return std::nullopt;
  usize n = 0;
  for (usize i = 0; i < MAX_SLOTS; ++i) {
    if (!is_executable_local(vt[i])) break;
    n = i + 1;
  }
  if (n >= 3) return n;
  return std::nullopt;
}

ObjWrap* book(void* p) noexcept {
  if (p == nullptr || !readable_local(reinterpret_cast<usize>(p), sizeof(ObjWrap))) return nullptr;
  auto* w = reinterpret_cast<ObjWrap*>(p);
  if ((w->magic & ~MAGIC_KIND_MASK) == MAGIC_BASE) return w;
  const usize vt = *reinterpret_cast<const usize*>(p);
  if (vt == reinterpret_cast<usize>(g_tables[static_cast<usize>(Kind::List)].vtbl.data()) &&
      readable_local(reinterpret_cast<usize>(p), LIST_BOOK_OFF + sizeof(ObjWrap))) {
    auto* b = reinterpret_cast<ObjWrap*>(static_cast<u8*>(p) + LIST_BOOK_OFF);
    if ((b->magic & ~MAGIC_KIND_MASK) == MAGIC_BASE) return b;
  }
  return nullptr;
}

void set_aux(void* p, u64 v) noexcept {
  if (ObjWrap* w = book(p)) w->aux = v;
}
u64 aux(void* p) noexcept {
  ObjWrap* w = book(p);
  return w != nullptr ? w->aux : 0;
}

void* unwrap(void* p) noexcept {
  ObjWrap* w = book(p);
  return w != nullptr ? w->real : p;
}

namespace {

i32 w_query_interface(void* this_, const Guid* riid, void** out);
u32 w_add_ref(void* this_) noexcept;
u32 w_release(void* this_) noexcept;
i32 list_reset_x(void* this_, void* allocator, void* initial, u32 flags);
void list_set_descriptor_heaps(void* this_, u32 num, void* const* heaps);
void list_execute_bundle(void* this_, void* bundle);
i32 queue_timestamp_frequency(void* this_, u64* out);
i32 queue_signal(void* this_, void* fence, u64 value);
i32 queue_wait(void* this_, void* fence, u64 value);
i32 queue_marker_gpu(void*) noexcept;
i32 queue_marker_timing(void*) noexcept;
i32 queue_clock_calibration(void* this_, u64* gpu, u64* cpu);
void queue_get_desc(void* this_, u8* out);
u32 fence_get_creation_flags(void* this_);
u64 fence_get_gpu_address(void* this_);
i32 fence_signal(void* this_, u64 value);
void queue_execute_command_lists(void* this_, u32 count, void* const* lists);

void rebuild(Kind kind) {
  KindTables& t = g_tables[static_cast<usize>(kind)];
  const usize pc = t.pc_slots.load(std::memory_order_relaxed);
  const void* const* fwd = fwd_table(kind);
  const void* const* hi = high_table(kind);
  for (usize i = 0; i < MAX_SLOTS; ++i) {
    usize p = 0;
    if (i == 0) {
      p = reinterpret_cast<usize>(&w_query_interface);
    } else if (i == 1) {
      p = reinterpret_cast<usize>(&w_add_ref);
    } else if (i == 2) {
      p = reinterpret_cast<usize>(&w_release);
    } else if (i == LIST_RESET_X && kind == Kind::List) {
      p = reinterpret_cast<usize>(&list_reset_x);
    } else if (i == 0x20 && kind == Kind::List) {
      p = reinterpret_cast<usize>(&list_set_descriptor_heaps);
    } else if (i == 0x1B && kind == Kind::List) {
      p = reinterpret_cast<usize>(&list_execute_bundle);
    } else if (i == 0x47 && kind == Kind::List) {
      p = reinterpret_cast<usize>(&bop32_entry);
    } else if (i == 0x48 && kind == Kind::List) {
      p = reinterpret_cast<usize>(&bop64_entry);
    } else if (i == 0x0A && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_execute_command_lists);
    } else if (i == 0x0E && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_marker_gpu);
    } else if (i == 0x0F && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_marker_timing);
    } else if (i == 0x10 && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_signal);
    } else if (i == 0x11 && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_wait);
    } else if (i == 0x12 && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_timestamp_frequency);
    } else if (i == 0x13 && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_clock_calibration);
    } else if (i == 0x1C && kind == Kind::Queue) {
      p = reinterpret_cast<usize>(&queue_get_desc);
    } else if (i == 0x0B && kind == Kind::Fence) {
      p = reinterpret_cast<usize>(&fence_get_creation_flags);
    } else if (i == 0x0C && kind == Kind::Fence) {
      p = reinterpret_cast<usize>(&fence_get_gpu_address);
    } else if (i == 0x0A && kind == Kind::Fence) {
      p = reinterpret_cast<usize>(&fence_signal);
    } else if (kind == Kind::List && LIST_PC_MAP[i] >= 0) {
      p = reinterpret_cast<usize>(cmdlist_layout() ? bridge_fwd_list_console_tbl[i] : bridge_fwd_list_map_tbl[i]);
    } else if (i < pc) {
      p = reinterpret_cast<usize>(fwd[i]);
    } else {
      p = reinterpret_cast<usize>(hi[i]);
    }
    t.vtbl[i].store(p, std::memory_order_relaxed);
  }
}

void ensure(Kind kind) {
  KindTables& t = g_tables[static_cast<usize>(kind)];
  std::call_once(t.once, [&] {
    t.pc_slots.store(kHeaderPcSlots[static_cast<usize>(kind)], std::memory_order_relaxed);
    rebuild(kind);
  });
}

struct RelEnt {
  usize obj = 0;
  usize vt = 0;
  u32 prev = 0;
  usize real = 0;
};
thread_local std::array<RelEnt, 16> g_rel_ring{};
thread_local usize g_rel_idx = 0;

void note_release(usize obj, usize vt, u32 prev, usize real) noexcept {
  const usize k = g_rel_idx;
  g_rel_ring[k % 16] = RelEnt{obj, vt, prev, real};
  g_rel_idx = k + 1;
}

std::mutex g_mirror_lock;
std::mutex g_mirrors_mutex;
std::vector<std::pair<usize, usize>> g_mirrors;
std::once_flag g_mirror_poller_once;

void fence_addref(void* real) noexcept {
  if (real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  reinterpret_cast<u32 (*)(void*)>(vt[1])(real);
}
u64 fence_completed(void* real) noexcept {
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  return reinterpret_cast<u64 (*)(void*)>(vt[8])(real);
}

void fence_trace_neg1(usize real, u64 value, const char* src) {
  if (value != ~0ULL || real == 0 || !devwrap::fence_trace_enabled()) return;
  const u64 completed = fence_completed(reinterpret_cast<void*>(real));
  devwrap::diag_line("FENCE -1 WRITE src=" + std::string(src) + " real=" + fmt_hex(real) +
                     " value=" + fmt_hex(value) + " real_completed=" + fmt_hex(completed) +
                     " tid=" + std::to_string(typed::current_tid()));
}

bool fence_mirror_monotonic_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_FENCE_MIRROR_MONOTONIC");
    return v && *v == "1";
  }();
  return on;
}

std::optional<u64> monotonic_next(u64 cur, u64 value) noexcept {
  if (value == ~0ULL || value < cur) return std::nullopt;
  return value;
}

bool fence_mirror_store(std::atomic<u64>* word, u64 value) noexcept {
  if (!fence_mirror_monotonic_enabled()) {
    word->store(value, std::memory_order_relaxed);
    return true;
  }
  u64 cur = word->load(std::memory_order_relaxed);
  while (true) {
    const auto next = monotonic_next(cur, value);
    if (!next) return false;
    if (word->compare_exchange_weak(cur, *next, std::memory_order_relaxed)) return true;
  }
}

[[noreturn]] void mirror_poller() {
  while (true) {
    std::this_thread::sleep_for(std::chrono::microseconds(500));
    std::vector<std::pair<usize, usize>> snapshot;
    {
      std::lock_guard<std::mutex> lock(g_mirrors_mutex);
      snapshot = g_mirrors;
    }
    for (const auto& [real, word] : snapshot) {
      if (real == 0 || word == 0) continue;
      const u64 value = fence_completed(reinterpret_cast<void*>(real));
      fence_trace_neg1(real, value, "poller");
      fence_mirror_store(reinterpret_cast<std::atomic<u64>*>(word), value);
    }
  }
}

std::mutex g_pending_bop_mutex;
std::vector<std::tuple<usize, u64, bool>> g_pending_bop;

} // namespace

usize bind_from_header(Kind kind, void* real) {
  ensure(kind);
  KindTables& t = g_tables[static_cast<usize>(kind)];
  const auto live_scan = measure_exec_vtable(real);
  const usize n = kHeaderPcSlots[static_cast<usize>(kind)];
  t.pc_slots.store(n, std::memory_order_relaxed);
  rebuild(kind);
  emit("OBJ " + std::string(kind_name(kind)) + " real=" + fmt_ptr(real) +
       " vt=" + fmt_hex(real != nullptr ? *reinterpret_cast<const usize*>(real) : 0) +
       " pc_slots=" + std::to_string(n) + " source=SDK_HEADER live_scan=" +
       (live_scan ? std::to_string(*live_scan) : std::string("None")) + " (diagnostic only)");
  return n;
}

void* wrap_with_iid(Kind kind, void* real, const Guid& asked) {
  ensure(kind);
  KindTables& t = g_tables[static_cast<usize>(kind)];
  auto* w = new ObjWrap();
  w->vtbl = reinterpret_cast<const usize*>(t.vtbl.data());
  w->real = real;
  w->refs.store(1, std::memory_order_relaxed);
  w->freed.store(0, std::memory_order_relaxed);
  w->magic = MAGIC_BASE | static_cast<u64>(static_cast<u32>(kind));
  w->asked_iid = asked;
  w->aux = 0;
  emit("OBJ " + std::string(kind_name(kind)) + " wrap=" + fmt_ptr(w) + " real=" + fmt_ptr(real) +
       " vtbl=" + fmt_ptr(t.vtbl.data()) +
       " pc_slots=" + std::to_string(t.pc_slots.load(std::memory_order_relaxed)));
  vt_audit::register_kind(reinterpret_cast<usize>(w), reinterpret_cast<usize>(real), kind_name(kind));
  vt_audit::audit(kind_name(kind), reinterpret_cast<usize>(w), reinterpret_cast<const usize*>(t.vtbl.data()), MAX_SLOTS);
  return w;
}

void* wrap(Kind kind, void* real) { return wrap_with_iid(kind, real, ZERO_GUID); }

void* wrap_console_list(void* real, const Guid& asked, u32 list_type) {
  ensure(Kind::List);
  KindTables& t = g_tables[static_cast<usize>(Kind::List)];
  const usize* vtbl = reinterpret_cast<const usize*>(t.vtbl.data());
  auto* obj = new ListObj();
  std::memset(obj, 0, sizeof(*obj));
  obj->vtbl = vtbl;
  obj->cref.store(1, std::memory_order_relaxed);
  obj->list_type = list_type;
  obj->book.vtbl = vtbl;
  obj->book.real = real;
  obj->book.refs.store(1, std::memory_order_relaxed);
  obj->book.freed.store(0, std::memory_order_relaxed);
  obj->book.magic = MAGIC_BASE | static_cast<u64>(static_cast<u32>(Kind::List));
  obj->book.asked_iid = asked;
  obj->book.aux = 0;
  emit("OBJ LIST wrap=" + fmt_ptr(obj) + " real=" + fmt_ptr(real) + " vtbl=" + fmt_ptr(vtbl) +
       " pc_slots=" + std::to_string(t.pc_slots.load(std::memory_order_relaxed)) +
       " layout=console type=" + std::to_string(list_type) +
       " put=" + fmt_ptr(reinterpret_cast<const u8*>(obj) + offsetof(ListObj, put)) +
       " book=" + fmt_ptr(reinterpret_cast<const u8*>(obj) + LIST_BOOK_OFF));
  vt_audit::register_kind(reinterpret_cast<usize>(obj), reinterpret_cast<usize>(real), "LIST");
  vt_audit::audit("LIST", reinterpret_cast<usize>(obj), vtbl, MAX_SLOTS);
  return obj;
}

namespace {

i32 w_query_interface(void* this_, const Guid* riid, void** out) {
  if (out == nullptr || riid == nullptr) return kEPointer;
  *out = nullptr;
  const Guid g = *riid;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  const Kind kind = decode_kind(static_cast<u32>(wp->magic & MAGIC_KIND_MASK)).value_or(Kind::List);
  usize accepted_n = 0;
  const Guid* accepted = accepted_guids(kind, accepted_n);
  bool ok = g == IID_UNKNOWN || g == wp->asked_iid;
  for (usize i = 0; !ok && i < accepted_n; ++i) ok = g == accepted[i];
  if (ok) {
    w_add_ref(this_);
    *out = this_;
    emit("OBJ " + std::string(kind_name(kind)) + " QueryInterface iid=" + fmt_guid(g) + " -> wrapper");
    return kSOK;
  }
  emit("OBJ " + std::string(kind_name(kind)) + " QueryInterface iid=" + fmt_guid(g) + " -> E_NOINTERFACE");
  devwrap::diag_line("QI " + std::string(kind_name(kind)) + " iid=" + fmt_guid(g) +
                     " -> E_NOINTERFACE (asked at creation: " + fmt_guid(wp->asked_iid) + ")");
  return kENoInterface;
}

u32 w_add_ref(void* this_) noexcept {
  ObjWrap* w = book(this_);
  if (w == nullptr) return 0;
  return w->refs.fetch_add(1, std::memory_order_relaxed) + 1;
}

u32 w_release(void* this_) noexcept {
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return 0;
  ObjWrap* w = wp;
  const u32 prev = w->refs.fetch_sub(1, std::memory_order_relaxed);
  if (devwrap::drain_ctx_enabled()) {
    note_release(reinterpret_cast<usize>(this_), reinterpret_cast<usize>(w->vtbl), prev,
                 reinterpret_cast<usize>(w->real));
  }
  if (prev == 0) {
    w->refs.store(0, std::memory_order_relaxed);
    return 0;
  }
  const u32 now = prev - 1;
  if (now == 0 && w->freed.exchange(1, std::memory_order_relaxed) == 0) {
    if ((w->magic & MAGIC_KIND_MASK) == static_cast<u64>(static_cast<u32>(Kind::List)) && w->aux != 0) {
      void* ap = reinterpret_cast<void*>(static_cast<usize>(w->aux));
      const usize* avt = *reinterpret_cast<const usize* const*>(ap);
      reinterpret_cast<u32 (*)(void*)>(avt[2])(ap);
    }
    const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
    reinterpret_cast<u32 (*)(void*)>(vt[2])(w->real);
  }
  return now;
}

i32 list_reset_x(void* this_, void* allocator, void* initial, u32 flags) {
  if (this_ == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  if (flags != 0) {
    devwrap::diag_line("list ResetX flags=" + fmt_hex(flags) + " -> E_NOTIMPL (console-only reset flags)");
    return kENotImpl;
  }
  const usize stored = static_cast<usize>(aux(this_));
  void* real_alloc = stored != 0 ? reinterpret_cast<void*>(stored) : allocator;
  // allocator unwrap mirrors Rust: stored aux if set else unwrap(allocator).
  if (stored == 0) real_alloc = unwrap(allocator);
  void* real_initial = unwrap(initial);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto reset = reinterpret_cast<i32 (*)(void*, void*, void*)>(vt[10]);
  const i32 hr = reset(w->real, real_alloc, real_initial);
  devwrap::diag_line("list ResetX allocator=" + fmt_ptr(allocator) + "->" + fmt_ptr(real_alloc) +
                     " initial=" + fmt_ptr(initial) + "->" + fmt_ptr(real_initial) +
                     " flags=" + std::to_string(flags) + " -> hr=" + fmt_hex(static_cast<u32>(hr)));
  return hr;
}

void list_set_descriptor_heaps(void* this_, u32 num, void* const* heaps) {
  if (this_ == nullptr) return;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto set = reinterpret_cast<void (*)(void*, u32, void* const*)>(vt[28]);
  if (num == 0) {
    set(w->real, 0, nullptr);
    return;
  }
  constexpr usize kMaxHeaps = 16;
  if (heaps == nullptr || !readable_local(reinterpret_cast<usize>(heaps), num * sizeof(void*)) ||
      num > kMaxHeaps) {
    devwrap::diag_line("list SetDescriptorHeaps num=" + std::to_string(num) +
                       " heaps=" + fmt_ptr(heaps) + " -> skipped (void, honest; max 16)");
    return;
  }
  void* real_heaps[16];
  usize unwrapped = 0;
  for (u32 i = 0; i < num; ++i) {
    real_heaps[i] = unwrap(heaps[i]);
    if (real_heaps[i] != heaps[i]) ++unwrapped;
  }
  set(w->real, num, real_heaps);
  devwrap::diag_line("list SetDescriptorHeaps num=" + std::to_string(num) +
                     " unwrapped=" + std::to_string(unwrapped) + " -> PC28");
}

void list_execute_bundle(void* this_, void* bundle) {
  if (this_ == nullptr) return;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return;
  void* real_bundle = unwrap(bundle);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto exec = reinterpret_cast<void (*)(void*, void*)>(vt[27]);
  exec(w->real, real_bundle);
  devwrap::diag_line("list ExecuteBundle bundle=" + fmt_ptr(bundle) + "->" + fmt_ptr(real_bundle) +
                     " -> PC27");
}

i32 queue_timestamp_frequency(void* this_, u64* out) {
  if (this_ == nullptr || out == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, u64*)>(vt[16]);
  u64 value = 0;
  const i32 hr = f(w->real, &value);
  if (hr >= 0) *out = value;
  devwrap::diag_line("queue slot=0x12 GetTimestampFrequency hr=" + fmt_hex(static_cast<u32>(hr)) +
                     " value=" + fmt_hex(value) + " (PC slot 16)");
  devwrap::pso_thread::note(0x12, hr, value);
  return hr;
}

i32 queue_signal(void* this_, void* fence, u64 value) {
  if (this_ == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, void*, u64)>(vt[14]);
  const i32 hr = f(w->real, unwrap(fence), value);
  devwrap::diag_line("queue slot=0x10 Signal fence=" + fmt_ptr(fence) + " value=" + fmt_hex(value) +
                     " -> hr=" + fmt_hex(static_cast<u32>(hr)) + " (PC slot 14)");
  devwrap::pso_thread::note(0x10, hr, value);
  devwrap::gpu_ring::note_signal(value);
  return hr;
}

i32 queue_wait(void* this_, void* fence, u64 value) {
  if (this_ == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, void*, u64)>(vt[15]);
  const i32 hr = f(w->real, unwrap(fence), value);
  devwrap::diag_line("queue slot=0x11 Wait fence=" + fmt_ptr(fence) + " value=" + fmt_hex(value) +
                     " -> hr=" + fmt_hex(static_cast<u32>(hr)) + " (PC slot 15)");
  devwrap::pso_thread::note(0x11, hr, value);
  devwrap::gpu_ring::note_wait(value);
  return hr;
}

i32 queue_marker_gpu(void*) noexcept {
  devwrap::pso_thread::note(0x0E, kSOK, 0);
  return kSOK;
}
i32 queue_marker_timing(void*) noexcept {
  devwrap::pso_thread::note(0x0F, kSOK, 0);
  return kSOK;
}

i32 queue_clock_calibration(void* this_, u64* gpu, u64* cpu) {
  if (this_ == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, u64*, u64*)>(vt[17]);
  const i32 hr = f(w->real, gpu, cpu);
  devwrap::pso_thread::note(0x13, hr, gpu != nullptr ? *gpu : 0);
  return hr;
}

void queue_get_desc(void* this_, u8* out) {
  if (this_ == nullptr || out == nullptr) return;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<void (*)(void*, u8*)>(vt[18]);
  f(w->real, out);
  devwrap::pso_thread::note(0x1C, kSOK, 0);
}

u32 fence_get_creation_flags(void* this_) {
  if (this_ == nullptr) return 0;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return 0;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return 0;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  return reinterpret_cast<u32 (*)(void*)>(vt[11])(w->real);
}

u64 fence_get_gpu_address(void* this_) {
  if (this_ == nullptr) return 0;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return 0;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE) return 0;
  std::lock_guard<std::mutex> guard(g_mirror_lock);
  if (w->aux == 0) {
    auto* mirror = new std::atomic<u64>{0};
    w->aux = reinterpret_cast<u64>(mirror);
    if (w->real != nullptr) {
      fence_addref(w->real);
      {
        std::lock_guard<std::mutex> lock(g_mirrors_mutex);
        g_mirrors.emplace_back(reinterpret_cast<usize>(w->real), reinterpret_cast<usize>(mirror));
      }
      std::call_once(g_mirror_poller_once, [] { std::thread(mirror_poller).detach(); });
    }
  }
  verify_ctx::on_fence_verify(static_cast<usize>(w->aux));
  return w->aux;
}

i32 fence_signal(void* this_, u64 value) {
  if (this_ == nullptr) return kEPointer;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return kEPointer;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return kEPointer;
  set_fence_mirror(this_, value);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, u64)>(vt[10]);
  const i32 hr = f(w->real, value);
  devwrap::diag_line("fence slot=0xa Signal value=" + fmt_hex(value) + " -> hr=" +
                     fmt_hex(static_cast<u32>(hr)) + " (PC slot 10)");
  return hr;
}

void queue_execute_command_lists(void* this_, u32 count, void* const* lists) {
  if (this_ == nullptr) return;
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->real == nullptr) return;
  std::vector<void*> real_lists;
  if (lists != nullptr && readable_local(reinterpret_cast<usize>(lists), count * sizeof(void*))) {
    real_lists.reserve(count);
    for (u32 i = 0; i < count; ++i) real_lists.push_back(unwrap(lists[i]));
  }
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto exec = reinterpret_cast<void (*)(void*, u32, void* const*, void* const*)>(vt[10]);
  exec(w->real, count, real_lists.data(), nullptr);
  devwrap::pso_thread::note(0x0A, kSOK, count);
  devwrap::gpu_ring::note_exec(count, real_lists.empty() ? 0 : reinterpret_cast<usize>(real_lists[0]));
  devwrap::exec_ring::note(count, real_lists.empty() ? 0 : reinterpret_cast<usize>(real_lists[0]));

  std::vector<std::tuple<usize, u64, bool>> pending;
  {
    std::lock_guard<std::mutex> lock(g_pending_bop_mutex);
    pending = std::move(g_pending_bop);
    g_pending_bop.clear();
  }
  if (pending.empty()) return;
  // BOP flush: create a fence, signal it on the queue, wait for completion.
  const usize* qvt = vt;
  const auto get_dev = reinterpret_cast<i32 (*)(void*, const Guid*, void**)>(qvt[7]);
  void* dev = nullptr;
  if (get_dev(w->real, &IID_PC_DEVICE, &dev) < 0 || dev == nullptr) {
    devwrap::diag_line("BOP flush: GetDevice failed -> pending dropped (honest)");
    return;
  }
  const usize* dvt = *reinterpret_cast<const usize* const*>(dev);
  const auto mk_fence = reinterpret_cast<i32 (*)(void*, u64, u32, const Guid*, void**)>(dvt[36]);
  void* fence = nullptr;
  const Guid kIidFence{0x0A753DCFu, 0xC4D8, 0x4B91, {0xAD, 0xF6, 0xBE, 0x5A, 0x60, 0xD9, 0x5A, 0x76}};
  if (mk_fence(dev, 0, 0, &kIidFence, &fence) < 0 || fence == nullptr) {
    devwrap::diag_line("BOP flush: CreateFence failed -> pending dropped (honest)");
    reinterpret_cast<u32 (*)(void*)>((*reinterpret_cast<const usize* const*>(dev))[2])(dev);
    return;
  }
  const auto queue_signal_fn = reinterpret_cast<void (*)(void*, void*, u64)>(qvt[14]);
  queue_signal_fn(w->real, fence, 1);
  HANDLE ev = CreateEventW(nullptr, 1, 0, nullptr);
  const usize* fvt = *reinterpret_cast<const usize* const*>(fence);
  const auto set_ev = reinterpret_cast<i32 (*)(void*, u64, void*)>(fvt[9]);
  const i32 shr = set_ev(fence, 1, ev);
  const u32 wait = (shr >= 0 && ev != nullptr) ? WaitForSingleObject(ev, 5000) : 0x102;
  if (wait == 0) {
    for (const auto& [dst, value, is64] : pending) {
      if (is64 && devwrap::writable(dst, 8)) {
        std::memcpy(reinterpret_cast<void*>(dst), &value, 8);
        devwrap::diag_line("BOP flush64 cpu dst=" + fmt_hex(dst) + " v=" + fmt_hex(value));
      } else if (!is64 && devwrap::writable(dst, 4)) {
        const u32 v = static_cast<u32>(value);
        std::memcpy(reinterpret_cast<void*>(dst), &v, 4);
        devwrap::diag_line("BOP flush32 cpu dst=" + fmt_hex(dst) + " v=" + fmt_hex(v));
      } else {
        devwrap::diag_line("BOP flush dst=" + fmt_hex(dst) + " not writable -> skipped");
      }
    }
  } else {
    devwrap::diag_line("BOP flush: fence wait=" + fmt_hex(wait) + " hr=" + fmt_hex(static_cast<u32>(shr)) +
                       " -> NOT flushed (honest)");
  }
  reinterpret_cast<u32 (*)(void*)>(fvt[2])(fence);
  reinterpret_cast<u32 (*)(void*)>((*reinterpret_cast<const usize* const*>(dev))[2])(dev);
  if (ev != nullptr) CloseHandle(ev);
}

} // namespace

void set_fence_mirror(void* this_, u64 value) noexcept {
  if (this_ == nullptr) return;
  std::lock_guard<std::mutex> guard(g_mirror_lock);
  ObjWrap* wp = book(this_);
  if (wp == nullptr) return;
  ObjWrap* w = wp;
  if ((w->magic & ~MAGIC_KIND_MASK) != MAGIC_BASE || w->aux == 0) return;
  if (readable_local(static_cast<usize>(w->aux), 8)) {
    fence_trace_neg1(reinterpret_cast<usize>(w->real), value, "signal");
    fence_mirror_store(reinterpret_cast<std::atomic<u64>*>(static_cast<usize>(w->aux)), value);
  }
}

std::string release_ring_dump() {
  std::string out;
  for (usize k = 0; k < 16; ++k) {
    const RelEnt& e = g_rel_ring[k];
    if (e.obj == 0) continue;
    if (!out.empty()) out += " ";
    char buf[192];
    std::snprintf(buf, sizeof(buf), "[%llu] obj=%s vt=%s prev=%u real=%s",
                  static_cast<unsigned long long>(k), fmt_hex(e.obj).c_str(), fmt_hex(e.vt).c_str(), e.prev,
                  fmt_hex(e.real).c_str());
    out += buf;
  }
  return out.empty() ? std::string("-") : out;
}
} // namespace proxy::objwrap

namespace proxy::objwrap {

extern "C" void bridge_log_call(u32 slot, usize a0, usize a1, usize a2, usize a3, u32 kind) {
  devwrap::pc_ring_note(devwrap::pc_ring_obj_slot(kind, slot), a0, a1, a2, a3);
  const auto k = decode_kind(kind);
  if (!k) return;
  emit("OBJ " + std::string(kind_name(*k)) + " slot=" + fmt_hex(slot) + " off=" + fmt_hex(slot * 8) +
       " rcx=" + fmt_hex(a0) + " rdx=" + fmt_hex(a1) + " r8=" + fmt_hex(a2) + " r9=" + fmt_hex(a3));
  if (*k == Kind::List && list_trace()) {
    devwrap::diag_line("list slot=" + fmt_hex(slot) + " off=" + fmt_hex(slot * 8) +
                       " rcx=" + fmt_hex(a0) + " rdx=" + fmt_hex(a1) + " r8=" + fmt_hex(a2) +
                       " r9=" + fmt_hex(a3) + " ret=" + fmt_hex(bridge_last_ret));
  }
}

extern "C" i32 bridge_log_high(u32 slot, u32 kind, const usize* regs, usize ret) {
  const auto k = decode_kind(kind);
  if (!k) return kENotImpl;
  if (*k == Kind::Allocator && slot == 0x9) {
    devwrap::diag_line("0x9 ALLOCATOR this=" + fmt_hex(regs[0]) + " a1=" + fmt_hex(regs[0]) +
                       " a2=" + fmt_hex(regs[1]) + " a3=" + fmt_hex(regs[2]));
  }
  if (*k == Kind::List && (slot == 0x47 || slot == 0x48)) {
    char slotbuf[16];
    std::snprintf(slotbuf, sizeof(slotbuf), "%x", slot);
    devwrap::diag_line("0x" + std::string(slotbuf) + " BOP this=" + fmt_hex(regs[0]) +
                       " dst=" + fmt_hex(regs[1]) + " value=" + fmt_hex(regs[2]) +
                       " flush=" + fmt_hex(regs[3]) + " ret=" + fmt_hex(ret));
  }
  if (*k == Kind::List && (slot == LIST_SYNC_TOP || slot == LIST_SYNC_BOTTOM)) {
    emit("OBJ " + std::string(kind_name(*k)) + " slot=" + fmt_hex(slot) + " off=" + fmt_hex(slot * 8) +
         " console sync marker -> S_OK (no-op)");
    return kSOK;
  }
  emit("OBJ " + std::string(kind_name(*k)) + " slot=" + fmt_hex(slot) + " off=" + fmt_hex(slot * 8) +
       " past measured PC vtable -> E_NOTIMPL");
  if (*k == Kind::Queue) {
    devwrap::pso_thread::note(slot, kENotImpl, 0);
  }
  devwrap::diag_line("high_slot " + std::string(kind_name(*k)) + " slot=" + fmt_hex(slot) +
                     " off=" + fmt_hex(slot * 8) + " -> E_NOTIMPL");
  return kENotImpl;
}

extern "C" i32 bridge_list_write32_bop(void*, u64 dst, u32 value, u32 flush) {
  if (flush != 0) {
    devwrap::diag_line("list Write32BOP flush=" + fmt_hex(flush) + " -> E_NOTIMPL (unmeasured)");
    return kENotImpl;
  }
  const u64 init = devwrap::writable(static_cast<usize>(dst), 8)
                       ? *reinterpret_cast<const u64*>(static_cast<usize>(dst))
                       : 0;
  {
    std::lock_guard<std::mutex> lock(g_pending_bop_mutex);
    g_pending_bop.emplace_back(static_cast<usize>(dst), value, false);
  }
  devwrap::diag_line("list Write32BOP dst=" + fmt_hex(dst) + " v=" + fmt_hex(value) +
                     " init=" + fmt_hex(init) + " -> deferred S_OK ret=" + fmt_hex(bridge_last_bop_ret));
  return kSOK;
}

extern "C" i32 bridge_list_write64_bop(void*, u64 dst, u64 value, u32 flush) {
  if (flush != 0) {
    devwrap::diag_line("list Write64BOP flush=" + fmt_hex(flush) + " -> E_NOTIMPL (unmeasured)");
    return kENotImpl;
  }
  const u64 init = devwrap::writable(static_cast<usize>(dst), 8)
                       ? *reinterpret_cast<const u64*>(static_cast<usize>(dst))
                       : 0;
  {
    std::lock_guard<std::mutex> lock(g_pending_bop_mutex);
    g_pending_bop.emplace_back(static_cast<usize>(dst), value, true);
  }
  devwrap::diag_line("list Write64BOP dst=" + fmt_hex(dst) + " v=" + fmt_hex(value) +
                     " init=" + fmt_hex(init) + " -> deferred S_OK ret=" + fmt_hex(bridge_last_bop_ret));
  return kSOK;
}

} // namespace proxy::objwrap
