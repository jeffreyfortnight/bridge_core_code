#pragma once
#include "core/base.h"

#include "proxy/guid.h"
#include "proxy/typed_common.h"

#include <optional>
#include <string>

namespace proxy::gfxdev {
using core::i32;
using core::u32;
using core::u64;
using core::u8;
using core::usize;
using Guid = proxy::Guid;

inline constexpr Guid IID_IUNKNOWN{0, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
inline constexpr Guid IID_ID3D12OBJECT{0xC4FEC28Fu, 0x7966, 0x4E95, {0x9F, 0x94, 0xF4, 0x31, 0xCB, 0x56, 0xC3, 0xB8}};
inline constexpr Guid IID_ID3D12DEVICECHILD{0x905DB94Bu, 0xA00C, 0x4140, {0x9D, 0xF5, 0x2B, 0x64, 0xCA, 0x9E, 0xA3, 0x57}};
inline constexpr Guid IID_ID3D12DEVICE{0x189819F1u, 0x1DB6, 0x4B57, {0xBE, 0x54, 0x18, 0x21, 0x33, 0x9B, 0x85, 0xF7}};
inline constexpr Guid IID_ID3D12DEVICE1{0x77ACCE80u, 0x638E, 0x4E65, {0x88, 0x95, 0xC1, 0xF2, 0x33, 0x86, 0x86, 0x3E}};

[[nodiscard]] std::string guid_text(const Guid& g);
[[nodiscard]] const char* known_iid_name(const Guid& g) noexcept;

inline constexpr usize PARAMS_DUMP_BYTES = 128;

struct ParamsHead {
  u32 version = 0;
  u32 process_debug_flags = 0;
  bool operator==(const ParamsHead&) const noexcept = default;
};
[[nodiscard]] std::optional<ParamsHead> decode_params_head(const u8* bytes, usize len) noexcept;

enum class OutWrite { Untouched, Null, Tripwire };

struct DeviceOutcome {
  i32 hr = 0;
  OutWrite out = OutWrite::Untouched;
  const char* grade = "";
  const char* reason = "";
};

[[nodiscard]] DeviceOutcome decide(typed::DeviceMode mode, bool has_out) noexcept;
} // namespace proxy::gfxdev

extern "C" proxy::gfxdev::i32 rtc_typed_d3d12_xbox_create_device(void* adapter, const void* params,
                                                                const proxy::gfxdev::Guid* riid, void** pp_device);
