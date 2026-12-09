// R2: mirror of the Rust unit test in typed_chad.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/handlers/chad_x.h"
#include "proxy/typed_common.h"

using namespace proxy::chad;

#pragma warning(push)
#pragma warning(disable : 4127) // layout constants are compile-time by design
TEST(chad_packed_layouts_match_the_header) {
  CHECK(ACTIVATION_BYTES == 5 * 4 + 8);
  CHECK(COMMAND_BYTES == 2 * 4 + 3 * 8);
  CHECK(STATUS_BYTES == 3 * 4 + 4);
  CHECK(static_cast<u32>(XDSP_E_NO_DEVICE_RESOURCES) == 0x8AC810A2u);
  CHECK(static_cast<u32>(XDSP_E_NOT_ALL_HANDLES_DEACTIVATED) == 0x8AC810A4u);
}
#pragma warning(pop)

TEST(chad_submit_without_apu_mode_is_notimpl) {
  // RTC_APU is unset in the test env: both bridge-gated entry points refuse
  // exactly like the oracle (dry DSP only under RTC_APU=2 / bridge on).
  u32 seq = 7;
  CHECK(rtc_typed_xdsp_submit_command(nullptr, nullptr, &seq) == proxy::typed::E_NOTIMPL);
  CHECK(rtc_typed_xdsp_disconnect(nullptr) == proxy::typed::E_NOTIMPL);
  CHECK(rtc_typed_xdsp_deactivate(nullptr) == proxy::typed::E_NOTIMPL);
}
