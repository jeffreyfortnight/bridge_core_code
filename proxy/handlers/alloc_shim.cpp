// R2: C++ port of proxy/crates/rtc-proxy/src/typed_alloc.rs (XMemAlloc heap
// family for alloc_shim / xmem.dll). The XMemVirtualAlloc* exports live in
// typed_alloc_xmem.cpp / typed_xmem_phys.cpp; rtc_xmem_section_for_va in
// phys_map.cpp.
#include "core/base.h"

#include "alloc_shim_generated.h"
#include "proxy/runtime.h"

#include <windows.h>

#include <atomic>
#include <cstring>

namespace {

using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 kErrorNotSupported = 50;
inline constexpr u32 kHeapZeroMemory = 8;
inline constexpr usize kWsStatsSize = 120;

std::atomic<void*> g_heap{nullptr};

void* heap() noexcept {
  void* h = g_heap.load(std::memory_order_acquire);
  if (h != nullptr) return h;
  void* n = HeapCreate(0, 0, 0);
  const bool own = n != nullptr;
  if (!own) n = GetProcessHeap();
  void* expected = nullptr;
  if (g_heap.compare_exchange_strong(expected, n, std::memory_order_acq_rel, std::memory_order_acquire)) {
    return n;
  }
  if (own) HeapDestroy(n);
  return expected;
}

void* alloc_impl(usize idx, usize size, u64 attr) noexcept {
  void* p = HeapAlloc(heap(), kHeapZeroMemory, size);
  proxy::runtime::note(idx, {static_cast<core::u64>(size), attr, 0, 0},
                       static_cast<core::u64>(reinterpret_cast<usize>(p)));
  return p;
}

void free_impl(usize idx, void* addr, u64 attr) noexcept {
  if (addr != nullptr) HeapFree(heap(), 0, addr);
  proxy::runtime::note(idx, {static_cast<core::u64>(reinterpret_cast<usize>(addr)), attr, 0, 0}, 0);
}

core::u64 unsupported(usize idx, std::array<core::u64, 4> args) noexcept {
  const core::u64 v = proxy::runtime::typed_ret(idx, args);
  if (v == 0) SetLastError(kErrorNotSupported);
  proxy::runtime::note(idx, args, v);
  return v;
}

} // namespace

extern "C" void* rtc_t_alloc(core::usize size, core::u64 attributes) noexcept {
  return alloc_impl(proxy::generated::SLOT_ALLOC, size, attributes);
}
extern "C" void* rtc_t_alloc_default(core::usize size, core::u64 attributes) noexcept {
  return alloc_impl(proxy::generated::SLOT_ALLOC_DEFAULT, size, attributes);
}
extern "C" void rtc_t_free(void* address, core::u64 attributes) noexcept {
  free_impl(proxy::generated::SLOT_FREE, address, attributes);
}
extern "C" void rtc_t_free_default(void* address, core::u64 attributes) noexcept {
  free_impl(proxy::generated::SLOT_FREE_DEFAULT, address, attributes);
}
extern "C" core::i32 rtc_t_free_physical_pages(core::usize number_of_pages,
                                               const core::usize* page_array) noexcept {
  return static_cast<core::i32>(unsupported(
      proxy::generated::SLOT_FREE_PHYSICAL_PAGES,
      {static_cast<core::u64>(number_of_pages), static_cast<core::u64>(reinterpret_cast<usize>(page_array)), 0,
       0}));
}
extern "C" core::i32 rtc_t_get_ws_stats(core::u32 working_set_flags, void* statistics) noexcept {
  const std::array<core::u64, 4> args = {working_set_flags,
                                         static_cast<core::u64>(reinterpret_cast<usize>(statistics)), 0, 0};
  const core::u64 v = proxy::runtime::typed_ret(proxy::generated::SLOT_GET_WS_STATS, args);
  if (v != 0 && statistics != nullptr && reinterpret_cast<usize>(statistics) % 8 == 0) {
    std::memset(statistics, 0, kWsStatsSize);
  }
  if (v == 0) SetLastError(kErrorNotSupported);
  proxy::runtime::note(proxy::generated::SLOT_GET_WS_STATS, args, v);
  return static_cast<core::i32>(v);
}
extern "C" core::i32 rtc_t_is_tools_mem_available() noexcept {
  return static_cast<core::i32>(unsupported(proxy::generated::SLOT_IS_TOOLS_MEM_AVAILABLE, {0, 0, 0, 0}));
}
