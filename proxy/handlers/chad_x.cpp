// R2 scaffold for chad_x: typed bodies are ported in the chad_x increment
// (Rust oracle: typed_chad.rs). Until then each typed entry falls back to
// the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "chad_x_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_xdsp_activate(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XDSP_ACTIVATE, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xdsp_connect_max_streams(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XDSP_CONNECT_MAX_STREAMS, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xdsp_deactivate(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XDSP_DEACTIVATE, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xdsp_disconnect(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XDSP_DISCONNECT, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xdsp_submit_command(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XDSP_SUBMIT_COMMAND, {a, b, c, d});
}
