// R2 scaffold for apu_x: typed bodies are ported in the apu_x increment
// (Rust oracle: typed_apu.rs). Until then each typed entry falls back to
// the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "apu_x_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_acphal_allocate_shape_contexts(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_ACPHAL_ALLOCATE_SHAPE_CONTEXTS,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_typed_acphal_create(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_ACPHAL_CREATE, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_acphal_release_shape_contexts(core::u64 a, core::u64 b, core::u64 c,
                                                             core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_ACPHAL_RELEASE_SHAPE_CONTEXTS,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_alloc(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_ALLOC, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_create_heap(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_CREATE_HEAP, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_free(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_FREE, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_is_virtual_address_valid(core::u64 a, core::u64 b, core::u64 c,
                                                            core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_IS_VIRTUAL_ADDRESS_VALID,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_map_apu_address(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_MAP_APU_ADDRESS, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_apu_map_virtual_address(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_APU_MAP_VIRTUAL_ADDRESS, {a, b, c, d});
}
