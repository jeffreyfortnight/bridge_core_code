// R2 scaffold for audio_x: typed bodies are ported in the audio_x increment
// (Rust oracle: typed_xapu.rs). Until then each typed entry falls back to
// the slot default return through runtime::typed_ret.
#include "core/base.h"
#include "audio_x_generated.h"
#include "proxy/runtime.h"

extern "C" core::u64 rtc_typed_xapu_connect(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XAPU_CONNECT, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xapu_dequeue_result(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XAPU_DEQUEUE_RESULT, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xapu_disconnect(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XAPU_DISCONNECT, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xapu_enqueue_command(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XAPU_ENQUEUE_COMMAND, {a, b, c, d});
}
extern "C" core::u64 rtc_typed_xapu_get_result_count(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_TYPED_XAPU_GET_RESULT_COUNT, {a, b, c, d});
}
extern "C" core::u64 rtc_xapu_bridge_owe(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_XAPU_BRIDGE_OWE, {a, b, c, d});
}
extern "C" core::u64 rtc_xapu_bridge_live(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return proxy::runtime::typed_ret(proxy::generated::SLOT_RTC_XAPU_BRIDGE_LIVE, {a, b, c, d});
}
