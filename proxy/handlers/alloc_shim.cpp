// R2 scaffold for alloc_shim: typed bodies are ported in the alloc_shim
// increment (Rust oracle: typed_alloc_xmem.rs/typed_xmem_phys.rs/phys_map.rs).
// Until then each typed entry falls back to the slot default return through
// runtime::typed_ret.
#include "core/base.h"
#include "alloc_shim_generated.h"
#include "proxy/runtime.h"

// Cross-DLL lookup target for gfx_x (devwrap section_lookup). The real
// body (phys_map section_for_va) lands with the alloc_shim port; returning
// 0 ("no section") is the same outcome as the symbol being absent.
extern "C" core::i32 rtc_xmem_section_for_va(core::usize va, core::usize* out_section,
                                             core::usize* out_offset) {
  (void)va;
  if (out_section == nullptr || out_offset == nullptr) return -1;
  return 0;
}

extern "C" core::u64 rtc_t_alloc(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_ALLOC, {a, b, c, d});
}
extern "C" core::u64 rtc_t_alloc_default(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_ALLOC_DEFAULT, {a, b, c, d});
}
extern "C" core::u64 rtc_t_free(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_FREE, {a, b, c, d});
}
extern "C" core::u64 rtc_t_free_default(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_FREE_DEFAULT, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xmem_virtual_alloc(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XMEM_VIRTUAL_ALLOC, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xmem_allocate_physical_pages(core::u64 a, core::u64 b, core::u64 c,
                                                            core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XMEM_ALLOCATE_PHYSICAL_PAGES,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_t_free_physical_pages(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_FREE_PHYSICAL_PAGES, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xmem_map_physical_pages(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XMEM_MAP_PHYSICAL_PAGES, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xmem_map_physical_pages_scatter(core::u64 a, core::u64 b, core::u64 c,
                                                               core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XMEM_MAP_PHYSICAL_PAGES_SCATTER,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xmem_transfer_memory(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XMEM_TRANSFER_MEMORY, {a, b, c, d});
}
extern "C" core::u64 rtc_t_get_ws_stats(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_GET_WS_STATS, {a, b, c, d});
}
extern "C" core::u64 rtc_t_is_tools_mem_available(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_IS_TOOLS_MEM_AVAILABLE, {a, b, c, d});
}
