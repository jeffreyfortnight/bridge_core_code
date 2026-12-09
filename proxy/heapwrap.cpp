// R2: C++ port of proxy/crates/rtc-proxy/src/heapwrap.rs.
#include "proxy/heapwrap.h"

#include "proxy/devwrap_log.h"
#include "proxy/vt_audit.h"

#include <windows.h>

#include <array>
#include <cstdio>
#include <cstring>
#include <string>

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

extern "C" void fwd_get_private_data();
extern "C" void fwd_set_private_data();
extern "C" void fwd_set_private_data_interface();
extern "C" void fwd_set_name();
extern "C" void fwd_get_device();

namespace proxy::heapwrap {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kENoInterface = static_cast<i32>(0x80004002u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);

const Guid kIidUnknown{0, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
const Guid kIidDescHeap{0x8EFB471Du, 0x616C, 0x4F49, {0x90, 0xF7, 0x12, 0x7B, 0xB7, 0x63, 0xFA, 0x51}};
const Guid kIidD3d12Object{0xC4FEC28Fu, 0x7966, 0x4E95, {0x9F, 0x94, 0xF4, 0x31, 0xCB, 0x56, 0xC3, 0xB8}};
const Guid kIidD3d12DeviceChild{0x905DB94Bu, 0xA00C, 0x4140, {0x9D, 0xF5, 0x2B, 0x64, 0xCA, 0x9E, 0xA3, 0x57}};
const Guid kIidD3d12Pageable{0x63EE58FBu, 0x1268, 0x4835, {0x86, 0xDA, 0xF0, 0x08, 0xCE, 0x62, 0xF0, 0xD6}};

std::string fmt_guid(const Guid& g) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "{%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x}", g.d1, g.d2, g.d3,
                g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
  return buf;
}
std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

i32 heap_add_ref_impl(void* this_) noexcept {
  auto* w = reinterpret_cast<HeapWrap*>(this_);
  return static_cast<i32>(w->refs.fetch_add(1, std::memory_order_relaxed) + 1);
}
i32 heap_release_impl(void* this_) noexcept {
  if (this_ == nullptr) return 0;
  auto* w = reinterpret_cast<HeapWrap*>(this_);
  const u32 prev = w->refs.fetch_sub(1, std::memory_order_relaxed);
  if (prev == 0) {
    w->refs.store(0, std::memory_order_relaxed);
    return 0;
  }
  const u32 left = prev - 1;
  if (left == 0 && w->freed.exchange(1, std::memory_order_relaxed) == 0) {
    const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
    const auto rel = reinterpret_cast<u32 (*)(void*)>(vt[2]);
    rel(w->real);
  }
  return static_cast<i32>(left);
}

void heap_get_desc_impl(usize a0, usize a1, usize, usize) {
  const usize out = a1;
  if (out >= 0x10000 && devwrap::writable(out, 16)) {
    const auto* w = reinterpret_cast<const HeapWrap*>(a0);
    const std::array<u32, 4> d = w->desc;
    for (usize i = 0; i < 4; ++i) std::memcpy(reinterpret_cast<void*>(out + i * 4), &d[i], 4);
    char buf[256];
    std::snprintf(buf, sizeof(buf), "DESCHEAP GetDesc this=%s out=%s wrote=[%u,%u,%u,%s]",
                  fmt_hex(a0).c_str(), fmt_hex(out).c_str(), d[0], d[1], d[2], fmt_hex(d[3]).c_str());
    devwrap::log(buf);
  }
}

usize own_module_base() noexcept {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(&own_module_base), &m) != 0 &&
      m != nullptr)
    return reinterpret_cast<usize>(m);
  return 0;
}

std::pair<std::string, usize> module_of(usize addr) {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(reinterpret_cast<LPCVOID>(addr)), &m) == 0 ||
      m == nullptr)
    return {"?", addr};
  const usize base = reinterpret_cast<usize>(m);
  wchar_t buf[260];
  const u32 n = GetModuleFileNameW(m, buf, 260);
  std::string full = n > 0 ? std::string(reinterpret_cast<const char*>(buf)) : "?";
  // buf is wide; rebuild as narrow via conversion of the used range.
  if (n > 0) {
    std::wstring wide(buf, buf + (n < 260 ? n : 260));
    const usize pos = wide.find_last_of(L"\\/");
    std::wstring name = pos == std::wstring::npos ? wide : wide.substr(pos + 1);
    full.clear();
    for (wchar_t c : name) full.push_back(c < 128 ? static_cast<char>(c) : '?');
  }
  return {full.empty() ? "?" : full, addr - base};
}

std::string caller_desc_impl() {
  constexpr usize kSlop = 0x100000;
  const usize own = own_module_base();
  void* frames[8]{};
  const usize n = RtlCaptureStackBackTrace(1, 8, frames, nullptr);
  for (usize i = 0; i < n; ++i) {
    const usize a = reinterpret_cast<usize>(frames[i]);
    if (own != 0 && a >= own && a < own + kSlop) continue;
    const auto [m, rva] = module_of(a);
    return m + "+" + fmt_hex(rva);
  }
  return "?";
}

usize call_slot(void* this_, usize slot, u32 console_slot) {
  auto* w = reinterpret_cast<HeapWrap*>(this_);
  if (w->real == nullptr) {
    devwrap::log("NULLSLOT kind=HEAP this=" + fmt_ptr(this_) +
                 " real=NULL console_slot=" + std::to_string(console_slot) +
                 " pc_slot=" + std::to_string(slot) + " -> 0 (honest)");
    return 0;
  }
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const usize target = vt == nullptr ? 0 : vt[slot];
  if (target == 0 || !vt_audit::is_executable(target)) {
    const usize rlen = vt_audit::real_len(w->real, 256);
    devwrap::log("NULLSLOT kind=HEAP this=" + fmt_ptr(this_) + " real=" + fmt_ptr(w->real) +
                 " console_slot=" + std::to_string(console_slot) + " pc_slot=" + std::to_string(slot) +
                 " target=" + fmt_hex(target) + " real_vt_len=" + std::to_string(rlen) +
                 " caller=" + caller_desc() + " -> 0 (honest, was rip=0)");
    return 0;
  }
  const auto f = reinterpret_cast<usize (*)(void*, usize*)>(target);
  usize out = 0;
  f(w->real, &out);
  return out;
}

usize heap_get_cpu_handle_impl(void* this_) {
  auto* w = reinterpret_cast<HeapWrap*>(this_);
  if (w->start != 0) {
    devwrap::log("HEAP GetCPUDescriptorHandleForHeapStart -> " + fmt_hex(w->start) + " (console base)");
    return w->start;
  }
  const usize handle = call_slot(this_, 9, 9);
  devwrap::log("HEAP GetCPUDescriptorHandleForHeapStart -> " + fmt_hex(handle));
  return handle;
}
usize heap_get_gpu_handle_impl(void* this_) {
  auto* w = reinterpret_cast<HeapWrap*>(this_);
  if (w->start != 0) {
    devwrap::log("HEAP GetGPUDescriptorHandleForHeapStart -> " + fmt_hex(w->start) + " (console base)");
    return w->start;
  }
  const usize handle = call_slot(this_, 10, 10);
  devwrap::log("HEAP GetGPUDescriptorHandleForHeapStart -> " + fmt_hex(handle));
  return handle;
}

i32 heap_unknown_impl(void* this_) {
  devwrap::log("HEAP slot past the PC interface this=" + fmt_ptr(this_) + " -> E_NOTIMPL");
  return kENotImpl;
}

const std::array<usize, 160>& heap_vtbl() {
  static const std::array<usize, 160> table = [] {
    std::array<usize, 160> a{};
    a.fill(reinterpret_cast<usize>(&heap_unknown_impl));
    a[0] = reinterpret_cast<usize>(&heap_query_interface);
    a[1] = reinterpret_cast<usize>(&heap_add_ref_impl);
    a[2] = reinterpret_cast<usize>(&heap_release_impl);
    a[3] = reinterpret_cast<usize>(&fwd_get_private_data);
    a[4] = reinterpret_cast<usize>(&fwd_set_private_data);
    a[5] = reinterpret_cast<usize>(&fwd_set_private_data_interface);
    a[6] = reinterpret_cast<usize>(&fwd_set_name);
    a[7] = reinterpret_cast<usize>(&fwd_get_device);
    a[8] = reinterpret_cast<usize>(&heap_get_desc_impl);
    a[9] = reinterpret_cast<usize>(&heap_get_cpu_handle_impl);
    a[10] = reinterpret_cast<usize>(&heap_get_gpu_handle_impl);
    return a;
  }();
  return table;
}

std::pair<usize, bool> classify_real(void* real) {
  const usize len = vt_audit::real_len(real, 64);
  bool is_desc = false;
  if (real != nullptr) {
    const usize* vt = *reinterpret_cast<const usize* const*>(real);
    const auto qi = reinterpret_cast<i32 (*)(void*, const Guid*, void**)>(vt[0]);
    void* p = nullptr;
    if (qi(real, &kIidDescHeap, &p) >= 0 && p != nullptr) {
      is_desc = true;
      const usize* rvt = *reinterpret_cast<const usize* const*>(p);
      const auto rel = reinterpret_cast<u32 (*)(void*)>(rvt[2]);
      rel(p);
    }
  }
  return {len, is_desc};
}

} // namespace

i32 heap_query_interface(void* this_, const Guid* riid, void** out) {
  if (out == nullptr || riid == nullptr) return kEPointer;
  *out = nullptr;
  const Guid g = *riid;
  if (g == kIidUnknown || g == kIidDescHeap || g == kIidD3d12Object || g == kIidD3d12DeviceChild ||
      g == kIidD3d12Pageable) {
    heap_add_ref_impl(this_);
    *out = this_;
    devwrap::log("HEAP QueryInterface iid=" + fmt_guid(g) + " -> wrapper");
    return kSOK;
  }
  devwrap::log("HEAP QueryInterface iid=" + fmt_guid(g) + " -> E_NOINTERFACE (honest)");
  return kENoInterface;
}

void* unwrap(void* p) noexcept {
  if (p == nullptr || !devwrap::readable(reinterpret_cast<usize>(p), sizeof(HeapWrap))) return p;
  const auto* w = reinterpret_cast<const HeapWrap*>(p);
  return w->magic == HEAP_MAGIC ? w->real : p;
}

void* wrap_console(void* real, usize start, const std::array<u32, 4>& desc) {
  if (vt_audit::is_on()) {
    const auto [len, is_desc] = classify_real(real);
    devwrap::log("HEAP REALTYPE real=" + fmt_ptr(real) + " vt_len=" + std::to_string(len) +
                 " is_ID3D12DescriptorHeap=" + (is_desc ? "true" : "false"));
  }
  auto* w = new HeapWrap();
  w->vtbl = heap_vtbl().data();
  w->real = real;
  w->refs.store(1, std::memory_order_relaxed);
  w->freed.store(0, std::memory_order_relaxed);
  w->magic = HEAP_MAGIC;
  w->start = start;
  w->desc = desc;
  devwrap::log("HEAP wrap=" + fmt_ptr(w) + " real=" + fmt_ptr(real) + " vtbl=" + fmt_ptr(w->vtbl) +
               " pc_slots=11");
  vt_audit::register_kind(reinterpret_cast<usize>(w), reinterpret_cast<usize>(real), "HEAP");
  vt_audit::audit("HEAP", reinterpret_cast<usize>(w), heap_vtbl().data(), 160);
  return w;
}

void* wrap(void* real) { return wrap_console(real, 0, {0, 0, 0, 0}); }

usize heap_get_cpu_handle(void* this_) noexcept { return heap_get_cpu_handle_impl(this_); }
usize heap_get_gpu_handle(void* this_) noexcept { return heap_get_gpu_handle_impl(this_); }

std::string caller_desc() { return caller_desc_impl(); }
} // namespace proxy::heapwrap
