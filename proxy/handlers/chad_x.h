#pragma once
#include "core/base.h"

namespace proxy::chad {
using core::i32;
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 kFacilityXdsp = 0xAC8;
constexpr i32 xdsp_error(u32 code) noexcept {
  return static_cast<i32>(0x80000000u | (kFacilityXdsp << 16) | code);
}
inline constexpr i32 XDSP_E_NO_DEVICE_RESOURCES = xdsp_error(0x10A2);
inline constexpr i32 XDSP_E_NOT_ALL_HANDLES_DEACTIVATED = xdsp_error(0x10A4);
inline constexpr usize ACTIVATION_BYTES = 28;
inline constexpr usize COMMAND_BYTES = 32;
inline constexpr usize STATUS_BYTES = 16;
} // namespace proxy::chad

extern "C" proxy::chad::i32 rtc_typed_xdsp_connect_max_streams(void* base, proxy::chad::u32 base_len,
                                                              proxy::chad::u32 ir_seconds,
                                                              proxy::chad::u32 max_streams,
                                                              proxy::chad::u32 max_channels,
                                                              void** handle_out);
extern "C" proxy::chad::i32 rtc_typed_xdsp_disconnect(void* handle);
extern "C" proxy::chad::i32 rtc_typed_xdsp_activate(void* client, const void* params, void** status_out,
                                                    void** stream_out);
extern "C" proxy::chad::i32 rtc_typed_xdsp_deactivate(void* stream);
extern "C" proxy::chad::i32 rtc_typed_xdsp_submit_command(void* stream, const void* command,
                                                         proxy::chad::u32* sequence_out);
