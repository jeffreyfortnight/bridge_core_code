#pragma once
#include "core/base.h"

#include <utility>

namespace proxy::rootsig {
using core::i32;
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 CONSOLE_FLAG_MASK = 0xFF000000u;

struct RootSignatureDesc {
  u32 num_parameters;
  const void* parameters;
  u32 num_static_samplers;
  const void* static_samplers;
  u32 flags;
};
static_assert(sizeof(RootSignatureDesc) == 40);
static_assert(offsetof(RootSignatureDesc, num_parameters) == 0);
static_assert(offsetof(RootSignatureDesc, parameters) == 8);
static_assert(offsetof(RootSignatureDesc, num_static_samplers) == 16);
static_assert(offsetof(RootSignatureDesc, static_samplers) == 24);
static_assert(offsetof(RootSignatureDesc, flags) == 32);

struct VersionedDesc {
  u32 version;
  u32 pad;
  RootSignatureDesc desc;
};
static_assert(sizeof(VersionedDesc) == 48);
static_assert(offsetof(VersionedDesc, version) == 0);
static_assert(offsetof(VersionedDesc, desc) == 8);
static_assert(offsetof(VersionedDesc, desc) + offsetof(RootSignatureDesc, flags) == 0x28);

[[nodiscard]] std::pair<u32, u32> mask_console_flags(u32 flags) noexcept;
} // namespace proxy::rootsig

extern "C" proxy::rootsig::i32 rtc_typed_d3d12_serialize_versioned_root_signature(
    const proxy::rootsig::VersionedDesc* desc, void** pp_blob, void** pp_error_blob);
