#pragma once
#include "core/base.h"

#include <array>
#include <optional>
#include <tuple>

namespace proxy::alloc_info {
using core::u16;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr usize MAX_DESCS = 8;

struct ResourceDesc {
  u32 dimension;
  u64 alignment;
  u64 width;
  u32 height;
  u16 depth_or_array_size;
  u16 mip_levels;
  u32 format;
  u32 sample_count;
  u32 sample_quality;
  u32 layout;
  u32 flags;
  [[nodiscard]] u32 mips() const noexcept { return mip_levels == 0 ? 32 : mip_levels; }
};
static_assert(sizeof(ResourceDesc) == 56);
static_assert(offsetof(ResourceDesc, dimension) == 0x00);
static_assert(offsetof(ResourceDesc, alignment) == 0x08);
static_assert(offsetof(ResourceDesc, width) == 0x10);
static_assert(offsetof(ResourceDesc, height) == 0x18);
static_assert(offsetof(ResourceDesc, depth_or_array_size) == 0x1C);
static_assert(offsetof(ResourceDesc, mip_levels) == 0x1E);
static_assert(offsetof(ResourceDesc, format) == 0x20);
static_assert(offsetof(ResourceDesc, sample_count) == 0x24);
static_assert(offsetof(ResourceDesc, sample_quality) == 0x28);
static_assert(offsetof(ResourceDesc, layout) == 0x2C);
static_assert(offsetof(ResourceDesc, flags) == 0x30);
[[nodiscard]] std::optional<ResourceDesc> resource_desc_read(const void* at) noexcept;
[[nodiscard]] ResourceDesc resource_desc_from_bytes(const u8* bytes) noexcept;

struct ResourceDesc1 {
  u32 dimension;
  u64 alignment;
  u64 width;
  u32 height;
  u16 depth_or_array_size;
  u16 mip_levels;
  u32 format;
  u32 sample_count;
  u32 sample_quality;
  u32 layout;
  u32 flags;
  std::array<u32, 3> sampler_feedback_mip_region;
  [[nodiscard]] ResourceDesc base() const noexcept;
};
static_assert(sizeof(ResourceDesc1) == 64);
static_assert(offsetof(ResourceDesc1, flags) == 48);
static_assert(offsetof(ResourceDesc1, sampler_feedback_mip_region) == 52);
[[nodiscard]] std::optional<ResourceDesc1> resource_desc1_read(const void* at) noexcept;
[[nodiscard]] ResourceDesc1 resource_desc1_from_bytes(const u8* bytes) noexcept;

struct Placement {
  u64 offset = 0;
  u64 alignment = 0;
  u64 size = 0;
  bool operator==(const Placement&) const noexcept = default;
};

struct AllocInfo {
  u64 size = 0;
  u64 alignment = 0;
  bool operator==(const AllocInfo&) const noexcept = default;
};
inline constexpr AllocInfo FAILED{~0ULL, 0};

[[nodiscard]] std::optional<std::tuple<u64, u64, u64>> texel_block(u32 format) noexcept;
[[nodiscard]] std::optional<std::tuple<u64, u64, u64>> texel_block_ex(u32 format, bool extended) noexcept;
[[nodiscard]] std::optional<AllocInfo> for_desc(const ResourceDesc& desc);
[[nodiscard]] std::optional<AllocInfo> place_descs(const ResourceDesc* descs, usize n, Placement* out,
                                                   usize out_cap);
[[nodiscard]] AllocInfo for_descs(const ResourceDesc* descs, usize n);
} // namespace proxy::alloc_info
