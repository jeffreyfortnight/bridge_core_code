// R2 scaffold for cred_x: typed bodies are ported in the cred_x increment
// (Rust oracle: typed_cred.rs). Until then each typed entry falls back to
// the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "cred_x_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_dstorage_get_factory(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_DSTORAGE_GET_FACTORY, {a, b, c, d});
}
