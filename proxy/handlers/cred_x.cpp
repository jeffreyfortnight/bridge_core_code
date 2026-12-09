// R2: C++ port of proxy/crates/rtc-proxy/src/typed_cred.rs (IDStorageFactoryX
// object model for cred_x / xcrdapi.dll). Format strings are kept identical
// to the Rust oracle (they land in the typed log).
#include "proxy/handlers/cred_x.h"

#include "cred_x_generated.h"
#include "proxy/inflate.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <array>
#include <atomic>
#include <initializer_list>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <new>
#include <string>
#include <utility>
#include <vector>

namespace proxy::cred {
namespace {

using SlotPtr = void*;

constexpr u32 kGenericRead = 0x80000000u;
constexpr u32 kFileShareRead = 0x00000001u;
constexpr u32 kOpenExisting = 3;
constexpr u32 kDuplicateSameAccess = 0x00000002u;
constexpr u32 kFileBegin = 0;

std::string fmt_hex(usize v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }
std::string fmt_hr(i32 hr) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%08x", static_cast<u32>(hr));
  return buf;
}
const char* fmt_bool(bool b) { return b ? "true" : "false"; }

void trace_line(const std::string& s) { typed::trace(s); }

bool readable_ok(usize addr, usize n) noexcept { return typed::readable_len(addr, n) >= n; }
bool writable_ok(usize addr, usize n) noexcept { return typed::writable_len(addr, n) >= n; }

template <typename T>
std::optional<T> read_guarded(const void* p) noexcept {
  if (p == nullptr || !readable_ok(reinterpret_cast<usize>(p), sizeof(T))) return std::nullopt;
  T v;
  std::memcpy(&v, p, sizeof(T));
  return v;
}

std::optional<Guid> guid_at(const Guid* p) noexcept { return read_guarded<Guid>(p); }

std::string wide_at(const u16* p, usize max_chars) {
  if (p == nullptr) return {};
  const usize bytes = typed::readable_len(reinterpret_cast<usize>(p), max_chars * 2);
  if (bytes < 2) return {};
  const usize n = bytes / 2;
  std::wstring w;
  for (usize i = 0; i < n; ++i) {
    u16 c;
    std::memcpy(&c, p + i, 2);
    if (c == 0) break;
    w.push_back(static_cast<wchar_t>(c));
  }
  if (w.empty()) return {};
  const int need = WideCharToMultiByte(CP_UTF8, 0, w.data(), -1, nullptr, 0, nullptr, nullptr);
  if (need <= 0) return {};
  std::string out(static_cast<usize>(need), '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), -1, out.data(), need, nullptr, nullptr);
  out.pop_back();
  return out;
}

std::optional<std::string> cstr_at(usize p, usize max) {
  const usize n = typed::readable_len(p, max);
  if (n == 0) return std::nullopt;
  std::string v;
  for (usize i = 0; i < n; ++i) {
    const u8 c = reinterpret_cast<const u8*>(p)[i];
    if (c == 0) break;
    v.push_back(static_cast<char>(c));
  }
  return v;
}

const Guid kFactoryX2{0x62959d11u, 0xd45f, 0x4884, {0xa0, 0xa3, 0xf7, 0x86, 0x2e, 0xa2, 0x43, 0xae}};
const Guid kFactoryX{0xfb3b54acu, 0xbf82, 0x463a, {0xb7, 0x77, 0x73, 0x19, 0x58, 0x37, 0x86, 0x4d}};
const Guid kFactoryX1{0xc74c2a5bu, 0x1e43, 0x46a5, {0xa2, 0x24, 0x91, 0x16, 0x35, 0x8e, 0x11, 0x18}};
const Guid kQueueX1{0x3c02cb0cu, 0xc050, 0x4195, {0x99, 0xa1, 0xa1, 0xce, 0x94, 0xba, 0x33, 0xc5}};
const Guid kQueueX{0xa3f6649au, 0x8c2c, 0x4b3a, {0x8b, 0x6e, 0x10, 0x18, 0x6a, 0x04, 0xb9, 0xbc}};
const Guid kQueueX2{0x3af5c948u, 0x6297, 0x426c, {0xbf, 0xfc, 0x8f, 0x18, 0x95, 0x9f, 0xb8, 0x7b}};
const Guid kStatusIid{0xcd66d752u, 0x2786, 0x44f7, {0x90, 0x70, 0xe2, 0xa6, 0xfd, 0xad, 0x3f, 0x1b}};
const Guid kFileIid{0x43704f9fu, 0x27c6, 0x4a9f, {0x88, 0x15, 0xd1, 0x65, 0x27, 0x89, 0x4d, 0xf4}};
const Guid kIidUnknown{0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};

const char* known_iid(const Guid& g) noexcept {
  if (g == kFactoryX2) return "IDStorageFactoryX2";
  if (g == kFactoryX) return "IDStorageFactoryX";
  if (g == kFactoryX1) return "IDStorageFactoryX1";
  if (g == kQueueX1) return "IDStorageQueueX1";
  if (g == kQueueX) return "IDStorageQueueX";
  if (g == kQueueX2) return "IDStorageQueueX2";
  if (g == kStatusIid) return "IDStorageStatusArrayX";
  if (g == kFileIid) return "IDStorageFileX";
  if (g == kIidUnknown) return "IUnknown";
  return "UNKNOWN";
}

enum class Mode { Off, Object };

Mode mode() noexcept {
  const auto v = typed::env_get("RTC_CRED_FACTORY");
  return (v && *v == "object") ? Mode::Object : Mode::Off;
}
const char* mode_name(Mode m) noexcept { return m == Mode::Object ? "Object" : "Off"; }

bool out_writable(void** out) noexcept {
  return out != nullptr && writable_ok(reinterpret_cast<usize>(out), sizeof(void*));
}
void write_out(void** out, void* v) noexcept {
  if (out_writable(out)) *out = v;
}
bool iid_accepts(const Guid* iid, std::initializer_list<const Guid*> allowed) noexcept {
  const auto g = guid_at(iid);
  if (!g) return false;
  if (*g == kIidUnknown) return true;
  for (const Guid* a : allowed)
    if (*g == *a) return true;
  return false;
}

std::string guid_name(const Guid* iid) {
  const auto g = guid_at(iid);
  if (!g) return "unreadable";
  return g->text() + " [" + known_iid(*g) + "]";
}

std::atomic<u32> g_slot_calls[16]{};
std::atomic<u32> g_refs{1};

u32 bump(std::atomic<u32>* counters, usize idx) noexcept {
  return counters[idx].fetch_add(1, std::memory_order_seq_cst) + 1;
}
void note(usize idx, const char* offset, const std::string& what) {
  const u32 n = bump(g_slot_calls, idx);
  if (n <= 64) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), " #%u", n);
    trace_line(std::string("CRED factory ") + offset + " " + what + buf);
  }
}

bool cred_trace_enabled() noexcept {
  const auto v = typed::env_get("RTC_DIAG_CRED_TRACE");
  return v && *v == "1";
}

bool is_our_vtbl(usize v) noexcept; // defined after the vtables

const char* classify_ret(usize p) noexcept {
  if (p == 0) return "NULL";
  if (!readable_ok(p, 8)) return "unreadable";
  const u8 b0 = *reinterpret_cast<const u8*>(p);
  usize w0 = 0;
  std::memcpy(&w0, reinterpret_cast<const void*>(p), sizeof(w0));
  if (b0 == 0x30) return "ASN1_SEQUENCE(cert?)";
  if (is_our_vtbl(w0)) return "OUR_OBJECT";
  if (readable_ok(w0, 8)) return "VTBL_LIKE";
  return "DATA";
}

u64 cred_caller_rva() noexcept {
  const usize base = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  if (base == 0) return 0;
  const usize lfanew = *reinterpret_cast<const u32*>(base + 0x3C);
  const usize size = *reinterpret_cast<const usize*>(base + lfanew + 24 + 56);
  void* frames[12];
  const u16 n = RtlCaptureStackBackTrace(1, 12, frames, nullptr);
  for (u16 i = 0; i < n && i < 12; ++i) {
    const usize a = reinterpret_cast<usize>(frames[i]);
    if (a >= base && a < base + size) return static_cast<u64>(a - base);
  }
  return 0;
}

// ---------- generic COM helpers over foreign vtables ----------
std::optional<usize> vtbl_slot(void* p, usize index) noexcept {
  if (p == nullptr || !readable_ok(reinterpret_cast<usize>(p), 8)) return std::nullopt;
  usize vt = 0;
  std::memcpy(&vt, p, sizeof(vt));
  const usize need = (index + 1) * 8;
  if (vt == 0 || !readable_ok(vt, need)) return std::nullopt;
  usize slot = 0;
  std::memcpy(&slot, reinterpret_cast<const void*>(vt + index * 8), sizeof(slot));
  if (slot == 0) return std::nullopt;
  return slot;
}
bool obj_addref(void* p) noexcept {
  if (const auto slot = vtbl_slot(p, 1)) {
    reinterpret_cast<u32 (*)(void*)>(*slot)(p);
    return true;
  }
  return false;
}
void obj_release(void* p) noexcept {
  if (const auto slot = vtbl_slot(p, 2)) reinterpret_cast<u32 (*)(void*)>(*slot)(p);
}

// ---------- factory object ----------
struct FactoryVtbl {
  SlotPtr slots[16];
};
struct FactoryObject {
  const FactoryVtbl* vtbl;
};
FactoryVtbl g_factory_vtbl;
FactoryObject g_object{&g_factory_vtbl};

i32 qi_impl(void* this_, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto g = guid_at(iid);
  const bool accept = g && (*g == kFactoryX2 || *g == kFactoryX || *g == kFactoryX1 || *g == kIidUnknown);
  note(0, "0x00", "QueryInterface iid=" + name + " -> " + (accept ? "S_OK" : "E_NOINTERFACE"));
  if (out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8)) {
    *out = accept ? this_ : nullptr;
  }
  if (accept) {
    g_refs.fetch_add(1, std::memory_order_seq_cst);
    return S_OK;
  }
  return E_NOINTERFACE;
}
u32 addref_impl(void*) noexcept { return g_refs.fetch_add(1, std::memory_order_seq_cst) + 1; }
u32 release_impl(void*) noexcept {
  u32 cur = g_refs.load(std::memory_order_seq_cst);
  while (true) {
    const u32 next = cur > 1 ? cur - 1 : 1;
    if (g_refs.compare_exchange_weak(cur, next, std::memory_order_seq_cst)) return next;
  }
}

struct Queue;
struct QueueVtbl;
Queue* queue_create(const QueueDesc& desc, u64 options);
StatusArray* status_array_create_impl(u32 capacity);
struct FileInstance;
FileInstance* file_create(void* handle);
bool file_is_ours(usize p) noexcept;
void q_submit_impl(void* this_);

i32 make_queue(usize note_idx, const char* off, const QueueDesc& desc, std::optional<u64> options,
               const std::string& iid_name, const Guid* iid, void** out) {
  const u64 opts = options.value_or(0);
  const std::string dtext = queue_desc_text(desc);
  if (desc.source_type > 1) {
    note(note_idx, off,
         "CreateQueue desc=" + dtext + " options=" + fmt_hex(opts) + " iid=" + iid_name +
             " -> E_INVALIDARG (source type)");
    write_out(out, nullptr);
    return E_INVALIDARG;
  }
  if (!iid_accepts(iid, {&kQueueX, &kQueueX1, &kQueueX2})) {
    note(note_idx, off,
         "CreateQueue desc=" + dtext + " options=" + fmt_hex(opts) + " iid=" + iid_name +
             " -> E_NOINTERFACE");
    write_out(out, nullptr);
    return E_NOINTERFACE;
  }
  if (!out_writable(out)) {
    note(note_idx, off,
         "CreateQueue desc=" + dtext + " options=" + fmt_hex(opts) + " iid=" + iid_name +
             " -> E_INVALIDARG (out not writable)");
    return E_INVALIDARG;
  }
  Queue* obj = queue_create(desc, opts);
  write_out(out, obj);
  note(note_idx, off,
       "CreateQueue desc=" + dtext + " options=" + fmt_hex(opts) + " iid=" + iid_name +
           " obj=" + fmt_ptr(obj) + " -> S_OK");
  return S_OK;
}

i32 create_queue_impl(void*, const void* desc, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto d = queue_desc_read(desc);
  const std::string text = d ? queue_desc_text(*d) : "unreadable(" + fmt_hex(reinterpret_cast<usize>(desc)) + ")";
  if (mode() != Mode::Object) {
    note(3, "0x18", "CreateQueue desc=" + text + " iid=" + name + " -> E_NOTIMPL (mode off)");
    write_out(out, nullptr);
    return E_NOTIMPL;
  }
  if (!d) {
    note(3, "0x18", "CreateQueue desc=" + text + " iid=" + name + " -> E_INVALIDARG (desc unreadable)");
    write_out(out, nullptr);
    return E_INVALIDARG;
  }
  return make_queue(3, "0x18", *d, std::nullopt, name, iid, out);
}

i32 create_queue1_impl(void*, const void* desc, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto d = queue_desc1_read(desc);
  const std::string text =
      d ? queue_desc1_text(*d) : "unreadable(" + fmt_hex(reinterpret_cast<usize>(desc)) + ")";
  if (mode() != Mode::Object) {
    note(10, "0x50", "CreateQueue1 desc=" + text + " iid=" + name + " -> E_NOTIMPL (mode off)");
    write_out(out, nullptr);
    return E_NOTIMPL;
  }
  if (!d) {
    note(10, "0x50", "CreateQueue1 desc=" + text + " iid=" + name + " -> E_INVALIDARG (desc unreadable)");
    write_out(out, nullptr);
    return E_INVALIDARG;
  }
  return make_queue(10, "0x50", d->head, d->options, name, iid, out);
}

i32 open_file_impl(void*, const u16* path, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  std::string p = wide_at(path, 260);
  if (p.empty()) p = "unreadable(" + fmt_hex(reinterpret_cast<usize>(path)) + ")";
  if (mode() != Mode::Object) {
    note(4, "0x20", "OpenFile path=\"" + p + "\" iid=" + name + " -> E_NOTIMPL (mode off)");
    if (out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8)) *out = nullptr;
    return E_NOTIMPL;
  }
  void* handle = CreateFileW(reinterpret_cast<LPCWSTR>(path), kGenericRead, kFileShareRead, nullptr,
                             kOpenExisting, 0, nullptr);
  if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
    const u32 gle = GetLastError();
    const i32 hr = static_cast<i32>(0x80070000u | (gle & 0xFFFFu));
    note(4, "0x20",
         "OpenFile path=\"" + p + "\" iid=" + name + " -> FAILED gle=" + std::to_string(gle) +
             " hr=" + fmt_hr(hr));
    if (out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8)) *out = nullptr;
    return hr;
  }
  FileInstance* obj = file_create(handle);
  if (out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8)) {
    *out = obj;
    note(4, "0x20",
         "OpenFile path=\"" + p + "\" iid=" + name + " handle=" + fmt_hex(reinterpret_cast<usize>(handle)) +
             " obj=" + fmt_hex(reinterpret_cast<usize>(obj)) + " -> S_OK");
    return S_OK;
  }
  CloseHandle(handle);
  note(4, "0x20", "OpenFile path=\"" + p + "\" iid=" + name + " -> E_INVALIDARG (out not writable)");
  return E_INVALIDARG;
}

i32 create_status_array_impl(void*, u32 capacity, const u8* name_ptr, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  std::string obj_name = cstr_at(reinterpret_cast<usize>(name_ptr), 64).value_or("");
  if (name_ptr == nullptr || !cstr_at(reinterpret_cast<usize>(name_ptr), 64))
    obj_name = "(" + fmt_hex(reinterpret_cast<usize>(name_ptr)) + ")";
  if (mode() != Mode::Object) {
    note(5, "0x28",
         "CreateStatusArray capacity=" + std::to_string(capacity) + " name=\"" + obj_name +
             "\" iid=" + name + " -> E_NOTIMPL (mode off)");
    write_out(out, nullptr);
    return E_NOTIMPL;
  }
  if (capacity == 0) {
    note(5, "0x28",
         "CreateStatusArray capacity=0 name=\"" + obj_name + "\" iid=" + name + " -> E_INVALIDARG");
    write_out(out, nullptr);
    return E_INVALIDARG;
  }
  if (!iid_accepts(iid, {&kStatusIid})) {
    note(5, "0x28",
         "CreateStatusArray capacity=" + std::to_string(capacity) + " name=\"" + obj_name +
             "\" iid=" + name + " -> E_NOINTERFACE");
    write_out(out, nullptr);
    return E_NOINTERFACE;
  }
  if (!out_writable(out)) {
    note(5, "0x28",
         "CreateStatusArray capacity=" + std::to_string(capacity) + " name=\"" + obj_name +
             "\" iid=" + name + " -> E_INVALIDARG (out not writable)");
    return E_INVALIDARG;
  }
  StatusArray* obj = status_array_create_impl(capacity);
  write_out(out, obj);
  note(5, "0x28",
       "CreateStatusArray capacity=" + std::to_string(capacity) + " name=\"" + obj_name +
           "\" iid=" + name + " obj=" + fmt_ptr(obj) + " -> S_OK");
  return S_OK;
}

i32 set_cpu_affinity_impl(void*, u64 affinity) {
  note(6, "0x30", "SetCpuAffinity affinity=" + fmt_hex(affinity) + " -> S_OK (hint not applied)");
  return S_OK;
}
void set_debug_flags_impl(void*, u32 flags) {
  note(7, "0x38", "SetDebugFlags flags=" + fmt_hex(flags) + " -> void (not applied)");
}
i32 set_staging_buffer_size_impl(void*, u32 size) {
  note(8, "0x40", "SetStagingBufferSize size=" + std::to_string(size) + " -> S_OK (hint not applied)");
  return S_OK;
}
void get_stats_impl(void*, u8* out) {
  if (out != nullptr) {
    note(9, "0x48", "GetStats out=" + fmt_hex(reinterpret_cast<usize>(out)) + " -> void (layout UNKNOWN; out untouched)");
  } else {
    note(9, "0x48", "GetStats out=null -> void");
  }
}
template <usize N>
usize missing_impl(void*) {
  note(N, "0x??", "unmapped slot touched -> E_NOTIMPL");
  return static_cast<usize>(static_cast<u32>(E_NOTIMPL));
}

// ---------- status array ----------
StatusVtbl g_status_vtbl;

i32 s_qi_impl(void* this_, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto g = guid_at(iid);
  const bool accept = g && (*g == kStatusIid || *g == kIidUnknown);
  if (!out_writable(out)) return E_INVALIDARG;
  *out = accept ? this_ : nullptr;
  if (accept) {
    reinterpret_cast<StatusArray*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst);
    return S_OK;
  }
  trace_line("CRED status array QueryInterface iid=" + name + " -> E_NOINTERFACE");
  return E_NOINTERFACE;
}
u32 s_addref_impl(void* this_) noexcept {
  return reinterpret_cast<StatusArray*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst) + 1;
}
u32 s_release_impl(void* this_) noexcept {
  auto* inst = reinterpret_cast<StatusArray*>(this_);
  const u32 prev = inst->refs.fetch_sub(1, std::memory_order_seq_cst);
  if (prev == 0) {
    inst->refs.store(0, std::memory_order_seq_cst);
    return 0;
  }
  const u32 left = prev - 1;
  if (left == 0) {
    delete[] inst->entries;
    delete inst;
  }
  return left;
}
u8 s_is_complete_impl(void* this_, u32 index) {
  if (this_ == nullptr) return 0;
  const auto* a = reinterpret_cast<const StatusArray*>(this_);
  if (index >= a->capacity) {
    trace_line("CRED status array IsComplete index=" + std::to_string(index) +
               " >= capacity=" + std::to_string(a->capacity) + " -> false");
    return 0;
  }
  return a->entries[index].load(std::memory_order_seq_cst) != E_PENDING ? 1 : 0;
}
i32 s_get_hresult_impl(void* this_, u32 index) {
  if (this_ == nullptr) return E_INVALIDARG;
  const auto* a = reinterpret_cast<const StatusArray*>(this_);
  if (index >= a->capacity) {
    trace_line("CRED status array GetHResult index=" + std::to_string(index) +
               " >= capacity=" + std::to_string(a->capacity) + " -> E_INVALIDARG");
    return E_INVALIDARG;
  }
  return a->entries[index].load(std::memory_order_seq_cst);
}

StatusArray* status_array_create_impl(u32 capacity) {
  auto* obj = new StatusArray();
  obj->vtbl = &g_status_vtbl;
  obj->refs.store(1, std::memory_order_seq_cst);
  obj->capacity = capacity;
  obj->entries = new std::atomic<i32>[capacity];
  for (u32 i = 0; i < capacity; ++i) obj->entries[i].store(E_PENDING, std::memory_order_seq_cst);
  return obj;
}

// ---------- queue ----------
struct Entry {
  enum class Kind { Request, Status, Signal, SetEvent } kind = Kind::Request;
  ConsoleRequest req{};
  StatusArray* array = nullptr;
  u32 index = 0;
  void* fence = nullptr;
  u64 value = 0;
  void* handle = nullptr;
};

struct QueueState {
  std::vector<Entry> entries;
  u32 failures = 0;
};

struct QueueVtbl {
  SlotPtr slots[14];
};
QueueVtbl g_queue_vtbl;

struct Queue {
  const QueueVtbl* vtbl;
  std::atomic<u32> refs;
  std::atomic<u32> closed;
  QueueDesc desc;
  u64 options;
  void* error_event;
  std::mutex state;
  QueueState st;
};

std::atomic<u32> g_q_calls[14]{};
void q_note(usize idx, const std::string& what) {
  const u32 n = bump(g_q_calls, idx);
  if (n <= 64 || n % 256 == 0) {
    trace_line("CRED queue " + what + " #" + std::to_string(n));
  }
}

constexpr usize kQSlotQi = 0;
constexpr usize kQSlotReq = 3;
constexpr usize kQSlotStatus = 4;
constexpr usize kQSlotSignal = 5;
constexpr usize kQSlotSubmit = 6;
constexpr usize kQSlotCancel = 7;
constexpr usize kQSlotClose = 8;
constexpr usize kQSlotEvent = 9;
constexpr usize kQSlotRecord = 10;
constexpr usize kQSlotQuery = 11;
constexpr usize kQSlotSete = 12;
constexpr usize kQSlotQuery1 = 13;

Queue* queue_create(const QueueDesc& desc, u64 options) {
  void* ev = CreateEventW(nullptr, 0, 0, nullptr);
  auto* q = new Queue();
  q->vtbl = &g_queue_vtbl;
  q->refs.store(1, std::memory_order_seq_cst);
  q->closed.store(0, std::memory_order_seq_cst);
  q->desc = desc;
  q->options = options;
  q->error_event = ev;
  return q;
}

void release_entry(const Entry& e) noexcept {
  switch (e.kind) {
    case Entry::Kind::Request:
      if (file_is_ours(e.req.file)) obj_release(reinterpret_cast<void*>(e.req.file));
      break;
    case Entry::Kind::Status:
      obj_release(e.array);
      break;
    case Entry::Kind::Signal:
      obj_release(e.fence);
      break;
    case Entry::Kind::SetEvent:
      break;
  }
}

i32 execute_request(const ConsoleRequest& r, u64 queue_source);
void drain_release_all(Queue* q) {
  std::lock_guard<std::mutex> lock(q->state);
  for (const Entry& e : q->st.entries) release_entry(e);
  q->st.entries.clear();
}

i32 q_qi_impl(void* this_, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto g = guid_at(iid);
  const bool accept = g && (*g == kQueueX || *g == kQueueX1 || *g == kQueueX2 || *g == kIidUnknown);
  q_note(kQSlotQi, "QueryInterface iid=" + name + " -> " + (accept ? "S_OK" : "E_NOINTERFACE"));
  if (!out_writable(out)) return E_INVALIDARG;
  *out = accept ? this_ : nullptr;
  if (accept) {
    reinterpret_cast<Queue*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst);
    return S_OK;
  }
  return E_NOINTERFACE;
}
u32 q_addref_impl(void* this_) noexcept {
  return reinterpret_cast<Queue*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst) + 1;
}
u32 q_release_impl(void* this_) noexcept {
  auto* inst = reinterpret_cast<Queue*>(this_);
  const u32 prev = inst->refs.fetch_sub(1, std::memory_order_seq_cst);
  if (prev == 0) {
    inst->refs.store(0, std::memory_order_seq_cst);
    return 0;
  }
  const u32 left = prev - 1;
  if (left == 0) {
    if (inst->error_event != nullptr) CloseHandle(inst->error_event);
    {
      std::lock_guard<std::mutex> lock(inst->state);
      for (const Entry& e : inst->st.entries) release_entry(e);
      inst->st.entries.clear();
    }
    delete inst;
  }
  return left;
}

void q_enqueue_request_impl(void* this_, const void* request) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  const u32 n = bump(g_q_calls, kQSlotReq);
  const auto req = console_request_read(request);
  if (!req) {
    if (n <= 64)
      trace_line("CRED queue EnqueueRequest #" + std::to_string(n) + " request=" +
                 fmt_hex(reinterpret_cast<usize>(request)) + " -> unreadable, dropped");
    return;
  }
  if (n <= 64 || n % 256 == 0)
    trace_line("CRED queue EnqueueRequest #" + std::to_string(n) + " " + console_request_text(*req));
  if (file_is_ours(req->file)) {
    obj_addref(reinterpret_cast<void*>(req->file));
  } else {
    trace_line("CRED queue EnqueueRequest #" + std::to_string(n) + " file=" + fmt_hex(req->file) +
               " is not our IDStorageFileX -> no AddRef (execute will refuse)");
  }
  bool submit_now = false;
  {
    std::lock_guard<std::mutex> lock(q->state);
    Entry e;
    e.kind = Entry::Kind::Request;
    e.req = *req;
    q->st.entries.push_back(e);
    const bool auto_submit = (q->options & 1u) == 0;
    const usize cap = q->desc.capacity > 0 ? q->desc.capacity : 1;
    submit_now = auto_submit && cap > 1 && q->st.entries.size() >= cap / 2;
  }
  if (submit_now) q_submit_impl(this_);
}

void q_enqueue_status_impl(void* this_, void* array, u32 index) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  q_note(kQSlotStatus, "EnqueueStatus array=" + fmt_ptr(array) + " index=" + std::to_string(index));
  if (array == nullptr || !readable_ok(reinterpret_cast<usize>(array), sizeof(StatusArray))) {
    trace_line("CRED queue EnqueueStatus -> array unreadable, entry dropped");
    return;
  }
  const auto* sa = reinterpret_cast<const StatusArray*>(array);
  const StatusVtbl* vt = nullptr;
  std::memcpy(&vt, sa, sizeof(vt));
  if (reinterpret_cast<usize>(vt) != reinterpret_cast<usize>(&g_status_vtbl)) {
    trace_line("CRED queue EnqueueStatus -> not our IDStorageStatusArrayX, entry dropped");
    return;
  }
  if (index >= sa->capacity) {
    trace_line("CRED queue EnqueueStatus index=" + std::to_string(index) +
               " >= capacity=" + std::to_string(sa->capacity) + " -> dropped (C1)");
    return;
  }
  obj_addref(array);
  Entry e;
  e.kind = Entry::Kind::Status;
  e.array = reinterpret_cast<StatusArray*>(array);
  e.index = index;
  std::lock_guard<std::mutex> lock(q->state);
  q->st.entries.push_back(e);
}

void q_enqueue_signal_impl(void* this_, void* fence, u64 value) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  q_note(kQSlotSignal, "EnqueueSignal fence=" + fmt_ptr(fence) + " value=" + fmt_hex(value));
  if (!obj_addref(fence))
    trace_line("CRED queue EnqueueSignal fence=" + fmt_ptr(fence) +
               " -> unreadable vtable, no AddRef (signal will refuse)");
  Entry e;
  e.kind = Entry::Kind::Signal;
  e.fence = fence;
  e.value = value;
  std::lock_guard<std::mutex> lock(q->state);
  q->st.entries.push_back(e);
}

void q_submit_impl(void* this_) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  if (q->closed.load(std::memory_order_seq_cst) != 0) {
    q_note(kQSlotSubmit, "Submit on a closed queue -> ignored");
    return;
  }
  std::vector<Entry> entries;
  {
    std::lock_guard<std::mutex> lock(q->state);
    entries = std::move(q->st.entries);
    q->st.entries.clear();
  }
  const usize count = entries.size();
  i32 first_error = S_OK;
  i32 any_error = S_OK;
  u32 failures = 0;
  for (Entry& e : entries) {
    switch (e.kind) {
      case Entry::Kind::Request: {
        const i32 hr = execute_request(e.req, q->desc.source_type);
        if (hr != S_OK) {
          if (first_error == S_OK) first_error = hr;
          if (any_error == S_OK) any_error = hr;
          ++failures;
        }
        if (file_is_ours(e.req.file)) obj_release(reinterpret_cast<void*>(e.req.file));
        break;
      }
      case Entry::Kind::Status:
        if (e.array != nullptr) e.array->set(e.index, first_error);
        obj_release(e.array);
        first_error = S_OK;
        break;
      case Entry::Kind::Signal:
        signal_fence(e.fence, e.value);
        obj_release(e.fence);
        first_error = S_OK;
        break;
      case Entry::Kind::SetEvent:
        if (e.handle != nullptr) SetEvent(e.handle);
        break;
    }
  }
  if (failures != 0) {
    u32 total = 0;
    {
      std::lock_guard<std::mutex> lock(q->state);
      q->st.failures += failures;
      total = q->st.failures;
    }
    trace_line("CRED queue Submit entries=" + std::to_string(count) +
               " failures=" + std::to_string(failures) + " first=" + fmt_hr(any_error) +
               " total=" + std::to_string(total) +
               " (error event not signalled: record layout not filled)");
  } else if (count != 0) {
    trace_line("CRED queue Submit entries=" + std::to_string(count) + " failures=0");
  }
}

void q_cancel_impl(void* this_, u64 mask, u64 value) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  std::vector<Entry> kept;
  u32 cancelled = 0;
  {
    std::lock_guard<std::mutex> lock(q->state);
    std::vector<Entry> drained = std::move(q->st.entries);
    q->st.entries.clear();
    for (Entry& e : drained) {
      if (e.kind == Entry::Kind::Request && (e.req.tag & mask) == value) {
        release_entry(e);
        ++cancelled;
      } else {
        kept.push_back(std::move(e));
      }
    }
    q->st.entries = std::move(kept);
  }
  q_note(kQSlotCancel,
         "CancelRequestsWithTag mask=" + fmt_hex(mask) + " value=" + fmt_hex(value) +
             " cancelled=" + std::to_string(cancelled));
}

void q_close_impl(void* this_) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  q->closed.store(1, std::memory_order_seq_cst);
  usize dropped = 0;
  {
    std::lock_guard<std::mutex> lock(q->state);
    dropped = q->st.entries.size();
    for (const Entry& e : q->st.entries) release_entry(e);
    q->st.entries.clear();
  }
  q_note(kQSlotClose, "Close dropped=" + std::to_string(dropped) + " pending entries");
}

void* q_get_error_event_impl(void* this_) noexcept {
  if (this_ == nullptr) return nullptr;
  q_note(kQSlotEvent, "GetErrorEvent");
  return reinterpret_cast<Queue*>(this_)->error_event;
}

void q_retrieve_error_record_impl(void* this_, void* record) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  u32 failures = 0;
  {
    std::lock_guard<std::mutex> lock(q->state);
    failures = q->st.failures;
  }
  if (record != nullptr && writable_ok(reinterpret_cast<usize>(record), 4)) {
    std::memcpy(record, &failures, 4);
  }
  q_note(kQSlotRecord,
         "RetrieveErrorRecord record=" + fmt_ptr(record) + " failures=" + std::to_string(failures) +
             " (detail not filled: layout size UNKNOWN)");
}

void q_query_impl(void* this_, void* info) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  if (!writable_ok(reinterpret_cast<usize>(info), 0x1C)) {
    q_note(kQSlotQuery, "Query info=" + fmt_ptr(info) + " -> not writable, nothing written");
    return;
  }
  u16 pending = 0;
  {
    std::lock_guard<std::mutex> lock(q->state);
    pending = static_cast<u16>(q->st.entries.size());
  }
  const u16 empty = static_cast<u16>(q->desc.capacity > pending ? q->desc.capacity - pending - 1 : 0);
  auto* dst = reinterpret_cast<u8*>(info);
  std::memcpy(dst, &q->desc, sizeof(QueueDesc));
  std::memcpy(dst + 0x18, &empty, 2);
  const u16 zero = 0;
  std::memcpy(dst + 0x1A, &zero, 2);
  q_note(kQSlotQuery,
         "Query info=" + fmt_ptr(info) + " pending=" + std::to_string(pending) +
             " empty=" + std::to_string(empty));
}

void q_enqueue_set_event_impl(void* this_, void* handle) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  q_note(kQSlotSete, "EnqueueSetEvent handle=" + fmt_ptr(handle));
  Entry e;
  e.kind = Entry::Kind::SetEvent;
  e.handle = handle;
  std::lock_guard<std::mutex> lock(q->state);
  q->st.entries.push_back(e);
}

void q_query1_impl(void* this_, void* info) {
  if (this_ == nullptr) return;
  auto* q = reinterpret_cast<Queue*>(this_);
  if (!writable_ok(reinterpret_cast<usize>(info), 0x24)) {
    q_note(kQSlotQuery1, "Query1 info=" + fmt_ptr(info) + " -> not writable, nothing written");
    return;
  }
  u16 pending = 0;
  {
    std::lock_guard<std::mutex> lock(q->state);
    pending = static_cast<u16>(q->st.entries.size());
  }
  const u16 empty = static_cast<u16>(q->desc.capacity > pending ? q->desc.capacity - pending - 1 : 0);
  QueueDesc1 full{q->desc, q->options};
  auto* dst = reinterpret_cast<u8*>(info);
  std::memcpy(dst, &full, sizeof(QueueDesc1));
  std::memcpy(dst + 0x20, &empty, 2);
  const u16 zero = 0;
  std::memcpy(dst + 0x22, &zero, 2);
  q_note(kQSlotQuery1,
         "Query1 info=" + fmt_ptr(info) + " pending=" + std::to_string(pending) +
             " empty=" + std::to_string(empty));
}

// ---------- file instance ----------
struct FileVtbl {
  SlotPtr slots[12];
};
struct FileInstance {
  const FileVtbl* vtbl;
  std::atomic<u32> refs;
  void* handle;
  std::atomic<u32> closed;
};
FileVtbl g_file_vtbl;

FileInstance* file_create(void* handle) {
  auto* obj = new FileInstance();
  obj->vtbl = &g_file_vtbl;
  obj->refs.store(1, std::memory_order_seq_cst);
  obj->handle = handle;
  obj->closed.store(0, std::memory_order_seq_cst);
  return obj;
}
bool file_is_ours(usize p) noexcept {
  if (p == 0 || !readable_ok(p, sizeof(FileInstance))) return false;
  usize vt = 0;
  std::memcpy(&vt, reinterpret_cast<const void*>(p), sizeof(vt));
  return vt == reinterpret_cast<usize>(&g_file_vtbl);
}

i32 f_qi_impl(void* this_, const Guid* iid, void** out) {
  const std::string name = guid_name(iid);
  const auto g = guid_at(iid);
  const bool accept = g && (*g == kFileIid || *g == kIidUnknown);
  note(4, "0x20/qi", "File::QueryInterface iid=" + name + " -> " + (accept ? "S_OK" : "E_NOINTERFACE"));
  if (out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8)) {
    *out = accept ? this_ : nullptr;
  }
  if (accept) {
    reinterpret_cast<FileInstance*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst);
    return S_OK;
  }
  return E_NOINTERFACE;
}
u32 f_addref_impl(void* this_) noexcept {
  return reinterpret_cast<FileInstance*>(this_)->refs.fetch_add(1, std::memory_order_seq_cst) + 1;
}
u32 f_release_impl(void* this_) noexcept {
  auto* inst = reinterpret_cast<FileInstance*>(this_);
  const u32 prev = inst->refs.fetch_sub(1, std::memory_order_seq_cst);
  if (prev == 0) {
    inst->refs.store(0, std::memory_order_seq_cst);
    return 0;
  }
  const u32 left = prev - 1;
  if (left == 0) {
    if (inst->handle != nullptr && inst->handle != INVALID_HANDLE_VALUE) CloseHandle(inst->handle);
    delete inst;
  }
  return left;
}
void f_close_impl(void* this_) {
  if (this_ == nullptr) return;
  reinterpret_cast<FileInstance*>(this_)->closed.store(1, std::memory_order_seq_cst);
  note(4, "0x20/close", "File::Close");
}
void* f_get_handle_impl(void* this_) {
  if (this_ == nullptr) return nullptr;
  auto* inst = reinterpret_cast<FileInstance*>(this_);
  void* dup = nullptr;
  const BOOL ok = DuplicateHandle(GetCurrentProcess(), inst->handle, GetCurrentProcess(), &dup, 0, 0,
                                  kDuplicateSameAccess);
  const u32 gle = ok == 0 ? GetLastError() : 0;
  note(4, "0x20/handle",
       "File::GetHandle ok=" + std::to_string(static_cast<i32>(ok)) + " dup=" + fmt_hex(reinterpret_cast<usize>(dup)) +
           " gle=" + std::to_string(gle));
  return dup;
}
template <usize N>
usize f_missing_impl(void*) {
  note(4, "0x20/??", "File slot " + std::to_string(N) + " touched -> E_NOTIMPL");
  return static_cast<usize>(static_cast<u32>(E_NOTIMPL));
}

bool is_our_vtbl(usize v) noexcept {
  return v == reinterpret_cast<usize>(&g_factory_vtbl) || v == reinterpret_cast<usize>(&g_file_vtbl) ||
         v == reinterpret_cast<usize>(&g_status_vtbl) || v == reinterpret_cast<usize>(&g_queue_vtbl);
}

void init_vtbls() {
  g_factory_vtbl.slots[0] = reinterpret_cast<SlotPtr>(&qi_impl);
  g_factory_vtbl.slots[1] = reinterpret_cast<SlotPtr>(&addref_impl);
  g_factory_vtbl.slots[2] = reinterpret_cast<SlotPtr>(&release_impl);
  g_factory_vtbl.slots[3] = reinterpret_cast<SlotPtr>(&create_queue_impl);
  g_factory_vtbl.slots[4] = reinterpret_cast<SlotPtr>(&open_file_impl);
  g_factory_vtbl.slots[5] = reinterpret_cast<SlotPtr>(&create_status_array_impl);
  g_factory_vtbl.slots[6] = reinterpret_cast<SlotPtr>(&set_cpu_affinity_impl);
  g_factory_vtbl.slots[7] = reinterpret_cast<SlotPtr>(&set_debug_flags_impl);
  g_factory_vtbl.slots[8] = reinterpret_cast<SlotPtr>(&set_staging_buffer_size_impl);
  g_factory_vtbl.slots[9] = reinterpret_cast<SlotPtr>(&get_stats_impl);
  g_factory_vtbl.slots[10] = reinterpret_cast<SlotPtr>(&create_queue1_impl);
  g_factory_vtbl.slots[11] = reinterpret_cast<SlotPtr>(&missing_impl<11>);
  g_factory_vtbl.slots[12] = reinterpret_cast<SlotPtr>(&missing_impl<12>);
  g_factory_vtbl.slots[13] = reinterpret_cast<SlotPtr>(&missing_impl<13>);
  g_factory_vtbl.slots[14] = reinterpret_cast<SlotPtr>(&missing_impl<14>);
  g_factory_vtbl.slots[15] = reinterpret_cast<SlotPtr>(&missing_impl<15>);

  g_status_vtbl.slots[0] = reinterpret_cast<SlotPtr>(&s_qi_impl);
  g_status_vtbl.slots[1] = reinterpret_cast<SlotPtr>(&s_addref_impl);
  g_status_vtbl.slots[2] = reinterpret_cast<SlotPtr>(&s_release_impl);
  g_status_vtbl.slots[3] = reinterpret_cast<SlotPtr>(&s_is_complete_impl);
  g_status_vtbl.slots[4] = reinterpret_cast<SlotPtr>(&s_get_hresult_impl);

  g_queue_vtbl.slots[0] = reinterpret_cast<SlotPtr>(&q_qi_impl);
  g_queue_vtbl.slots[1] = reinterpret_cast<SlotPtr>(&q_addref_impl);
  g_queue_vtbl.slots[2] = reinterpret_cast<SlotPtr>(&q_release_impl);
  g_queue_vtbl.slots[3] = reinterpret_cast<SlotPtr>(&q_enqueue_request_impl);
  g_queue_vtbl.slots[4] = reinterpret_cast<SlotPtr>(&q_enqueue_status_impl);
  g_queue_vtbl.slots[5] = reinterpret_cast<SlotPtr>(&q_enqueue_signal_impl);
  g_queue_vtbl.slots[6] = reinterpret_cast<SlotPtr>(&q_submit_impl);
  g_queue_vtbl.slots[7] = reinterpret_cast<SlotPtr>(&q_cancel_impl);
  g_queue_vtbl.slots[8] = reinterpret_cast<SlotPtr>(&q_close_impl);
  g_queue_vtbl.slots[9] = reinterpret_cast<SlotPtr>(&q_get_error_event_impl);
  g_queue_vtbl.slots[10] = reinterpret_cast<SlotPtr>(&q_retrieve_error_record_impl);
  g_queue_vtbl.slots[11] = reinterpret_cast<SlotPtr>(&q_query_impl);
  g_queue_vtbl.slots[12] = reinterpret_cast<SlotPtr>(&q_enqueue_set_event_impl);
  g_queue_vtbl.slots[13] = reinterpret_cast<SlotPtr>(&q_query1_impl);

  g_file_vtbl.slots[0] = reinterpret_cast<SlotPtr>(&f_qi_impl);
  g_file_vtbl.slots[1] = reinterpret_cast<SlotPtr>(&f_addref_impl);
  g_file_vtbl.slots[2] = reinterpret_cast<SlotPtr>(&f_release_impl);
  g_file_vtbl.slots[3] = reinterpret_cast<SlotPtr>(&f_close_impl);
  g_file_vtbl.slots[4] = reinterpret_cast<SlotPtr>(&f_get_handle_impl);
  g_file_vtbl.slots[5] = reinterpret_cast<SlotPtr>(&f_missing_impl<5>);
  g_file_vtbl.slots[6] = reinterpret_cast<SlotPtr>(&f_missing_impl<6>);
  g_file_vtbl.slots[7] = reinterpret_cast<SlotPtr>(&f_missing_impl<7>);
  g_file_vtbl.slots[8] = reinterpret_cast<SlotPtr>(&f_missing_impl<8>);
  g_file_vtbl.slots[9] = reinterpret_cast<SlotPtr>(&f_missing_impl<9>);
  g_file_vtbl.slots[10] = reinterpret_cast<SlotPtr>(&f_missing_impl<10>);
  g_file_vtbl.slots[11] = reinterpret_cast<SlotPtr>(&f_missing_impl<11>);
}

// ---------- request execution ----------
const char* inflate_error_name(inflate::Error e) noexcept {
  switch (e) {
    case inflate::Error::Header: return "Header";
    case inflate::Error::Truncated: return "Truncated";
    case inflate::Error::BadBlockType: return "BadBlockType";
    case inflate::Error::BadHuffman: return "BadHuffman";
    case inflate::Error::BadLength: return "BadLength";
    case inflate::Error::BadDistance: return "BadDistance";
    case inflate::Error::OutputOverflow: return "OutputOverflow";
    case inflate::Error::Adler: return "Adler";
  }
  return "?";
}

i32 finish_inflate(const u8* src, usize slen, u8* dst, usize dlen) {
  const auto r = inflate::zlib_decompress(src, slen, dst, dlen);
  if (r && *r == dlen) return S_OK;
  if (r) {
    trace_line("CRED queue inflate produced " + fmt_hex(*r) + " of " + fmt_hex(dlen) +
               " -> E_DSTORAGE_INVALID_DESTINATION_SIZE");
    return E_DSTORAGE_INVALID_DESTINATION_SIZE;
  }
  trace_line(std::string("CRED queue inflate failed: ") + inflate_error_name(r.error()));
  return E_FAIL;
}

std::optional<void*> file_handle_of(usize p, i32& hr) noexcept {
  if (p == 0 || !readable_ok(p, sizeof(FileInstance))) {
    trace_line("CRED queue read file=" + fmt_hex(p) + " -> E_INVALIDARG (object unreadable)");
    hr = E_INVALIDARG;
    return std::nullopt;
  }
  if (!file_is_ours(p)) {
    trace_line("CRED queue read file=" + fmt_hex(p) + " -> E_INVALIDARG (not our IDStorageFileX)");
    hr = E_INVALIDARG;
    return std::nullopt;
  }
  const auto* inst = reinterpret_cast<const FileInstance*>(p);
  if (inst->closed.load(std::memory_order_seq_cst) != 0) {
    trace_line("CRED queue read -> E_DSTORAGE_FILE_NOT_OPEN (Close was called)");
    hr = E_DSTORAGE_FILE_NOT_OPEN;
    return std::nullopt;
  }
  void* h = inst->handle;
  if (h == nullptr || h == INVALID_HANDLE_VALUE) {
    trace_line("CRED queue read file=" + fmt_hex(p) + " -> E_INVALIDARG (object unreadable)");
    hr = E_INVALIDARG;
    return std::nullopt;
  }
  return h;
}

i32 read_into(void* handle, u64 offset, u8* buf, usize n) noexcept {
  LARGE_INTEGER dist;
  dist.QuadPart = static_cast<LONGLONG>(offset);
  if (SetFilePointerEx(handle, dist, nullptr, kFileBegin) == 0) {
    const u32 gle = GetLastError();
    trace_line("CRED queue read offset=" + fmt_hex(static_cast<usize>(offset)) +
               " -> SetFilePointerEx gle=" + std::to_string(gle));
    return static_cast<i32>(0x80070000u | (gle & 0xFFFFu));
  }
  usize done = 0;
  while (done < n) {
    const u32 want = static_cast<u32>((n - done) > 0xFFFFFFFFull ? 0xFFFFFFFFull : (n - done));
    DWORD got = 0;
    const BOOL ok = ReadFile(handle, buf + done, want, &got, nullptr);
    if (ok == 0) {
      const u32 gle = GetLastError();
      trace_line("CRED queue read offset=" + fmt_hex(static_cast<usize>(offset)) + " done=" +
                 fmt_hex(done) + " -> ReadFile gle=" + std::to_string(gle));
      return static_cast<i32>(0x80070000u | (gle & 0xFFFFu));
    }
    if (got == 0) {
      trace_line("CRED queue read offset=" + fmt_hex(static_cast<usize>(offset)) + " done=" +
                 fmt_hex(done) + " of " + fmt_hex(n) + " -> E_DSTORAGE_END_OF_FILE");
      return E_DSTORAGE_END_OF_FILE;
    }
    done += got;
  }
  return S_OK;
}

i32 read_file_request(const ConsoleRequest& r, usize n) {
  i32 hr = S_OK;
  const auto handle = file_handle_of(r.file, hr);
  if (!handle) return hr;
  hr = read_into(*handle, r.file_offset, reinterpret_cast<u8*>(r.dest.ptr), n);
  if (hr == S_OK) {
    trace_line("CRED queue read file=" + fmt_hex(r.file) + " offset=" + fmt_hex(static_cast<usize>(r.file_offset)) +
               " n=" + fmt_hex(n) + " -> S_OK");
  }
  return hr;
}

i32 inflate_request(const ConsoleRequest& r) {
  const usize dlen = r.dest_size;
  const usize slen = r.source_size;
  if (slen == 0 || slen > (64u << 20)) {
    trace_line("CRED queue inflate src_size=" + fmt_hex(slen) + " -> E_INVALIDARG");
    return E_INVALIDARG;
  }
  u8* dst = reinterpret_cast<u8*>(r.dest.ptr);
  if (r.source_type() == 1) {
    if (!readable_ok(r.file, slen)) {
      trace_line("CRED queue inflate src=" + fmt_hex(r.file) + " n=" + fmt_hex(slen) +
                 " -> E_DSTORAGE_ACCESS_VIOLATION");
      return E_DSTORAGE_ACCESS_VIOLATION;
    }
    return finish_inflate(reinterpret_cast<const u8*>(r.file), slen, dst, dlen);
  }
  i32 hr = S_OK;
  const auto handle = file_handle_of(r.file, hr);
  if (!handle) return hr;
  std::vector<u8> buf(slen);
  hr = read_into(*handle, r.file_offset, buf.data(), slen);
  if (hr != S_OK) return hr;
  return finish_inflate(buf.data(), slen, dst, dlen);
}

i32 execute_request(const ConsoleRequest& r, u64 queue_source) {
  const bool dest_phys = ((r.options >> 21) & 1u) != 0;
  const bool src_phys = ((r.options >> 23) & 1u) != 0;
  const bool decomp = (r.options & 1u) != 0;
  const bool bcpack = ((r.options >> 1) & 0xFu) != 0;
  const u64 swizzle = (r.options >> 5) & 0xFFFFu;
  if (dest_phys || src_phys) {
    trace_line(std::string("CRED queue request dest_phys=") + fmt_bool(dest_phys) +
               " src_phys=" + fmt_bool(src_phys) +
               " -> E_NOTIMPL (page-array translation not implemented)");
    return E_NOTIMPL;
  }
  if (bcpack || swizzle != 0) {
    trace_line(std::string("CRED queue request bcpack=") + fmt_bool(bcpack) +
               " swizzle=" + fmt_hex(static_cast<usize>(swizzle)) +
               " -> E_NOTIMPL (no console BCPack/swizzle here)");
    return E_NOTIMPL;
  }
  if (r.source_type() != queue_source) {
    trace_line("CRED queue request source=" + std::to_string(r.source_type()) +
               " but queue source=" + std::to_string(queue_source) + " -> E_INVALIDARG");
    return E_INVALIDARG;
  }
  if (r.dest_size == 0) return S_OK;
  const usize dlen = r.dest_size;
  if (typed::writable_len(r.dest.ptr, dlen) < dlen) {
    trace_line("CRED queue request dst=" + fmt_hex(r.dest.ptr) + " n=" + fmt_hex(dlen) +
               " -> E_DSTORAGE_ACCESS_VIOLATION (destination not writable)");
    return E_DSTORAGE_ACCESS_VIOLATION;
  }
  if (decomp) return inflate_request(r);
  const usize n = dlen < r.source_size ? dlen : r.source_size;
  if (n == 0) return S_OK;
  if (r.source_type() == 1) {
    if (!readable_ok(r.file, n)) {
      trace_line("CRED queue request src=" + fmt_hex(r.file) + " n=" + fmt_hex(n) +
                 " -> E_DSTORAGE_ACCESS_VIOLATION");
      return E_DSTORAGE_ACCESS_VIOLATION;
    }
    std::memcpy(reinterpret_cast<void*>(r.dest.ptr), reinterpret_cast<const void*>(r.file), n);
    return S_OK;
  }
  return read_file_request(r, n);
}

} // namespace

std::string Guid::text() const {
  char buf[48];
  std::snprintf(buf, sizeof(buf), "{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", d1, d2, d3, d4[0],
                d4[1], d4[2], d4[3], d4[4], d4[5], d4[6], d4[7]);
  return buf;
}

std::optional<QueueDesc> queue_desc_read(const void* p) noexcept {
  if (p == nullptr || typed::readable_len(reinterpret_cast<usize>(p), 0x18) < 0x18) return std::nullopt;
  QueueDesc d;
  std::memcpy(&d, p, sizeof(d));
  return d;
}
QueueDesc queue_desc_from_bytes(const u8* b) noexcept {
  QueueDesc d;
  std::memcpy(&d, b, sizeof(d));
  return d;
}
std::string queue_desc_text(const QueueDesc& d) {
  std::string name = cstr_at(d.name, 64).value_or("");
  if (!name.empty() && cstr_at(d.name, 64)) {
  } else if (!cstr_at(d.name, 64)) {
    name = fmt_hex(d.name);
  }
  return "source=" + std::to_string(d.source_type) + " capacity=" + std::to_string(d.capacity) +
         " priority=" + std::to_string(static_cast<int>(d.priority)) + " name=" + name;
}

std::optional<QueueDesc1> queue_desc1_read(const void* p) noexcept {
  if (p == nullptr || typed::readable_len(reinterpret_cast<usize>(p), 0x20) < 0x20) return std::nullopt;
  QueueDesc1 d;
  std::memcpy(&d, p, sizeof(d));
  return d;
}
QueueDesc1 queue_desc1_from_bytes(const u8* b) noexcept {
  QueueDesc1 d;
  std::memcpy(&d, b, sizeof(d));
  return d;
}
std::string queue_desc1_text(const QueueDesc1& d) {
  return queue_desc_text(d.head) + " options=" + fmt_hex(static_cast<usize>(d.options));
}

ConsoleRequest console_request_from_bytes(const u8* b) noexcept {
  ConsoleRequest r;
  std::memcpy(&r, b, sizeof(r));
  return r;
}
std::optional<ConsoleRequest> console_request_read(const void* p) noexcept {
  if (p == nullptr || typed::readable_len(reinterpret_cast<usize>(p), 0x48) < 0x48) return std::nullopt;
  return console_request_from_bytes(reinterpret_cast<const u8*>(p));
}
std::string console_request_text(const ConsoleRequest& r) {
  return "options=" + fmt_hex(static_cast<usize>(r.options)) + " dst=" + fmt_hex(r.dest.ptr) +
         " dst_size=" + fmt_hex(r.dest_size) + " file=" + fmt_hex(r.file) +
         " off=" + fmt_hex(static_cast<usize>(r.file_offset)) +
         " src_size=" + fmt_hex(r.source_size) + " tag=" + fmt_hex(static_cast<usize>(r.tag));
}

StatusArray* status_array_create(u32 capacity) { return status_array_create_impl(capacity); }

void StatusArray::set(u32 index, i32 hr) noexcept {
  if (index < capacity) {
    entries[index].store(hr, std::memory_order_seq_cst);
  } else {
    trace_line("CRED status array set index=" + std::to_string(index) +
               " >= capacity=" + std::to_string(capacity) + " ignored");
  }
}

void signal_fence(void* fence, u64 value) noexcept {
  if (fence == nullptr) return;
  if (!readable_ok(reinterpret_cast<usize>(fence), 8)) {
    trace_line("CRED queue signal fence=" + fmt_ptr(fence) + " -> unreadable, skipped");
    return;
  }
  usize vt = 0;
  std::memcpy(&vt, fence, sizeof(vt));
  const usize need = (FENCE_SIGNAL_SLOT + 1) * 8;
  if (vt == 0 || !readable_ok(vt, need)) {
    trace_line("CRED queue signal fence=" + fmt_ptr(fence) + " vtbl=" + fmt_hex(vt) +
               " -> unreadable, skipped");
    return;
  }
  usize slot = 0;
  std::memcpy(&slot, reinterpret_cast<const void*>(vt + FENCE_SIGNAL_SLOT * 8), sizeof(slot));
  if (slot == 0) return;
  const i32 hr = reinterpret_cast<i32 (*)(void*, u64)>(slot)(fence, value);
  trace_line("CRED queue signal fence=" + fmt_ptr(fence) + " value=" + fmt_hex(static_cast<usize>(value)) +
             " -> hr=" + fmt_hr(hr));
}

} // namespace proxy::cred

extern "C" proxy::cred::i32 rtc_typed_dstorage_get_factory(const proxy::cred::Guid* iid, void** out) {
  using namespace proxy::cred;
  static const bool vtbls_ready = [] {
    init_vtbls();
    return true;
  }();
  (void)vtbls_ready;
  const Mode m = mode();
  const auto g = guid_at(iid);
  std::string iid_txt;
  if (g) {
    iid_txt = g->text() + " [" + known_iid(*g) + "]";
  } else {
    iid_txt = "unreadable(" + fmt_hex(reinterpret_cast<usize>(iid)) + ")";
  }
  const bool out_ok = out != nullptr && readable_ok(reinterpret_cast<usize>(out), 8);
  usize before = 0;
  if (out_ok) std::memcpy(&before, out, sizeof(before));
  i32 hr = E_NOTIMPL;
  if (m == Mode::Object) {
    if (!out_ok) {
      hr = E_INVALIDARG;
    } else if (g && (*g == kFactoryX2 || *g == kFactoryX || *g == kFactoryX1)) {
      *out = &g_object;
      hr = S_OK;
    } else {
      *out = nullptr;
      hr = E_NOINTERFACE;
    }
  }
  usize after = 0;
  if (out_ok) std::memcpy(&after, out, sizeof(after));
  trace_line("CRED DStorageGetFactory iid=" + iid_txt + " out=" +
             fmt_hex(reinterpret_cast<usize>(out)) + " out_ok=" + fmt_bool(out_ok) +
             " before=" + fmt_hex(before) + " after=" + fmt_hex(after) +
             " mode=" + mode_name(m) + " hr=" + fmt_hr(hr));
  if (cred_trace_enabled()) {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "CRED call export=DStorageGetFactory ordinal=%zu rcx=%s rdx=%s r8=0x0 r9=0x0 "
                  "ret=%s out=%s class=%s caller=IMG+%s",
                  proxy::generated::SLOT_RTC_TYPED_DSTORAGE_GET_FACTORY,
                  fmt_hex(reinterpret_cast<usize>(iid)).c_str(),
                  fmt_hex(reinterpret_cast<usize>(out)).c_str(), fmt_hr(hr).c_str(),
                  fmt_hex(after).c_str(), classify_ret(after),
                  fmt_hex(static_cast<usize>(cred_caller_rva())).c_str());
    trace_line(buf);
  }
  return hr;
}
