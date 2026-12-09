// R2 scaffold for gfx_extra: typed bodies are ported in the gfx_extra
// increment (Rust oracle: typed_gfx_extra.rs). Until then each typed entry
// falls back to the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "gfx_extra_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_xg_create_texture_computer(core::u64 a, core::u64 b, core::u64 c,
                                                          core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XG_CREATE_TEXTURE_COMPUTER,
                                   {a, b, c, d});
}
