// R2 scaffold for gfx_x: typed bodies are ported in the gfx_x increment
// (Rust oracle: devwrap.rs/objwrap.rs/typed_gfx_device.rs). Until then each
// typed entry falls back to the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "gfx_x_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_d3d12_configure_virtual_memory_x(core::u64 a, core::u64 b, core::u64 c,
                                                               core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_D3D12_CONFIGURE_VIRTUAL_MEMORY_X,
                                   {a, b, c, d});
}
extern "C" core::u64 rtc_typed_d3d12_serialize_versioned_root_signature(core::u64 a, core::u64 b,
                                                                        core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(
      proxy::generated::SLOT_RTC_TYPED_D3D12_SERIALIZE_VERSIONED_ROOT_SIGNATURE, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_d3d12_xbox_create_device(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_D3D12_XBOX_CREATE_DEVICE,
                                   {a, b, c, d});
}
