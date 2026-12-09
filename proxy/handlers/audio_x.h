#pragma once
#include "core/base.h"

#include <array>
#include <deque>
#include <map>

namespace proxy::xapu {
using core::i32;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr usize CONNECT_INPUT_BYTES = 24;
inline constexpr usize CONNECT_OUTPUT_BYTES = 16;
inline constexpr usize INPUT_BASE_DATA_LENGTH = 12;
inline constexpr usize INPUT_OPTIONS = 20;
inline constexpr usize CMD_ID_BYTES = 24;
inline constexpr usize ACTIVATE_BYTES = 56; // 24 + 4+4+8+4+4+8
inline constexpr usize PROCESS_BYTES = 64;  // 24 + 4+4+4+4+4+8+4+8
inline constexpr usize RESULT_BYTES = 80;
inline constexpr usize BRIDGE_TAIL = 64 << 10;
inline constexpr usize BRIDGE_SLICE = 4096;

[[nodiscard]] usize round_page(usize n) noexcept;
[[nodiscard]] std::array<u8, RESULT_BYTES> echo_only_result(const u8* id) noexcept;

struct Stream {
  u32 channels = 1;
  float start_pitch = 1.0f;
  bool active = false;
  u32 pending = 0;
};

struct Connection {
  usize base = 0;
  usize base_len = 0;
  usize event = 0;
  u32 options = 0;
  u32 process_type = 0;
  u32 max_streams = 0;
  u32 max_queued = 0;
  u32 max_frame_out = 0;
  std::map<u32, Stream> streams;
  std::deque<std::array<u8, RESULT_BYTES>> results;
  u32 total_commands = 0;
  u32 total_results = 0;
  usize tail = 0;
  usize tail_len = 0;
  u32 tail_cursor = 0;
};

[[nodiscard]] bool in_base(const Connection& c, u64 p, u64 len) noexcept;
std::array<u8, RESULT_BYTES> synth_result(Connection& c);
} // namespace proxy::xapu

extern "C" proxy::xapu::u32 rtc_xapu_bridge_owe(proxy::xapu::u32 n);
extern "C" proxy::xapu::u32 rtc_xapu_bridge_live();
extern "C" proxy::xapu::i32 rtc_typed_xapu_connect(const void* params, void* data, void** handle_out);
extern "C" proxy::xapu::i32 rtc_typed_xapu_disconnect(void* handle);
extern "C" proxy::xapu::i32 rtc_typed_xapu_enqueue_command(void* handle, void* command,
                                                          proxy::xapu::u32* total_out);
extern "C" proxy::xapu::i32 rtc_typed_xapu_dequeue_result(void* handle, void* result);
extern "C" proxy::xapu::u32 rtc_typed_xapu_get_result_count(void* handle, proxy::xapu::u32* total_out);
