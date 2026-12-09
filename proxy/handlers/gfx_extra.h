#pragma once
#include "core/base.h"

#include <array>
#include <atomic>
#include <optional>
#include <string>
#include <tuple>

namespace proxy::xg {
using core::i32;
using core::u16;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr usize XG_EXPECTED_VTBL_SLOTS = 14;
inline constexpr usize XG_SLOT_GET_RESOURCE_TILING = 10;
inline constexpr usize MAX_SUBTILINGS = 16;

struct ResourceDesc {
  u32 dimension;
  u32 pad0;
  u64 alignment;
  u64 width;
  u32 height;
  u16 depth_or_array;
  u16 mip_levels;
  u32 format;
  u32 sample_count;
  u32 sample_quality;
  u32 layout;
  u32 misc_flags;
};
static_assert(sizeof(ResourceDesc) == 0x38);
static_assert(offsetof(ResourceDesc, dimension) == 0x00);
static_assert(offsetof(ResourceDesc, alignment) == 0x08);
static_assert(offsetof(ResourceDesc, width) == 0x10);
static_assert(offsetof(ResourceDesc, height) == 0x18);
static_assert(offsetof(ResourceDesc, depth_or_array) == 0x1C);
static_assert(offsetof(ResourceDesc, mip_levels) == 0x1E);
static_assert(offsetof(ResourceDesc, format) == 0x20);
static_assert(offsetof(ResourceDesc, sample_count) == 0x24);
static_assert(offsetof(ResourceDesc, sample_quality) == 0x28);
static_assert(offsetof(ResourceDesc, layout) == 0x2C);
static_assert(offsetof(ResourceDesc, misc_flags) == 0x30);
[[nodiscard]] std::optional<ResourceDesc> resource_desc_read(const void* p) noexcept;
[[nodiscard]] std::string resource_desc_text(const ResourceDesc& d);

struct MipLayout {
  u64 size_bytes = 0;
  u64 offset_bytes = 0;
  u64 slice_2d_size_bytes = 0;
  u32 pitch_pixels = 0;
  u32 pitch_bytes = 0;
  u32 alignment_bytes = 0;
  u32 padded_width_elements = 0;
  u32 padded_height_elements = 0;
  u32 padded_depth_or_array_size = 0;
  u32 width_elements = 0;
  u32 height_elements = 0;
  u32 width_pixels = 0;
  u32 height_pixels = 0;
  u32 depth_or_array_size = 0;
  u32 sample_count = 0;
  u32 swizzle_mode = 0;
  u32 pad0 = 0;
  u64 bank_rotation_address_bit_mask = 0;
  u64 bank_rotation_bytes_per_slice = 0;
  u32 slice_depth_elements = 0;
  u32 is_mip_tail = 0;
  u32 mip_tail_offset = 0;
  u32 pad1 = 0;
};
static_assert(sizeof(MipLayout) == 0x70);

struct PlaneLayout {
  u32 usage = 0;
  u32 pad0 = 0;
  u64 size_bytes = 0;
  u64 slice_size_bytes = 0;
  u64 base_offset_bytes = 0;
  u64 base_alignment_bytes = 0;
  u32 bytes_per_element = 0;
  u32 standard_mip_count = 0;
  u32 mip_tail_mip_count = 0;
  u32 pad1 = 0;
  std::array<MipLayout, 15> mip_layout{};
};
static_assert(sizeof(PlaneLayout) == 0x6C8);
static_assert(offsetof(PlaneLayout, size_bytes) == 0x08);
static_assert(offsetof(PlaneLayout, bytes_per_element) == 0x28);
static_assert(offsetof(PlaneLayout, mip_layout) == 0x38);

struct ResourceLayout {
  u64 size_bytes = 0;
  u64 base_alignment_bytes = 0;
  u32 mip_levels = 0;
  u32 planes = 0;
  std::array<PlaneLayout, 4> plane{};
  u32 dimension = 0;
  u32 pad0 = 0;
};
static_assert(sizeof(ResourceLayout) == 0x1B40);
static_assert(offsetof(ResourceLayout, mip_levels) == 0x10);
static_assert(offsetof(ResourceLayout, plane) == 0x18);

struct PackedMips {
  u8 standard = 0;
  u8 packed = 0;
  u8 pad[2] = {0, 0};
  u32 tiles = 0;
  u32 start = 0;
  bool operator==(const PackedMips&) const noexcept = default;
};
static_assert(sizeof(PackedMips) == 0x0C);

struct TileShape {
  u32 width = 0;
  u32 height = 0;
  u32 depth = 0;
  bool operator==(const TileShape&) const noexcept = default;
};
static_assert(sizeof(TileShape) == 0x0C);

struct SubTiling {
  u32 width = 0;
  u16 height = 0;
  u16 depth = 0;
  u32 start = 0;
  bool operator==(const SubTiling&) const noexcept = default;
};
static_assert(sizeof(SubTiling) == 0x0C);
static_assert(offsetof(SubTiling, width) == 0x00);
static_assert(offsetof(SubTiling, height) == 0x04);
static_assert(offsetof(SubTiling, depth) == 0x06);
static_assert(offsetof(SubTiling, start) == 0x08);

struct TilingPlan {
  u32 tiles = 0;
  PackedMips packed{};
  TileShape shape{};
  std::array<SubTiling, MAX_SUBTILINGS> entries{};
  u32 count = 0;
  const char* grade = "";
  u32 standard = 0;
  u32 packed_mips = 0;
};

using FormatInfo = std::optional<std::tuple<usize, usize, usize, const char*>>;
[[nodiscard]] FormatInfo format_info_exact(u32 format) noexcept;
[[nodiscard]] std::array<usize, 3> thin_block(u32 block_log2, usize element_bytes, u32 samples) noexcept;
[[nodiscard]] usize ceil_div(usize a, usize b) noexcept;
[[nodiscard]] std::tuple<usize, usize, usize> copy_plan(usize total, usize row) noexcept;
[[nodiscard]] std::optional<TilingPlan> tiling_plan_inner(const ResourceDesc& d, bool exact, bool full);
[[nodiscard]] std::optional<TilingPlan> tiling_plan(const ResourceDesc& d);
[[nodiscard]] std::optional<ResourceLayout> full_layout(const ResourceDesc& d);

struct Computer {
  const void* const* vtbl;
  std::atomic<u32> refs;
  ResourceDesc desc;
};

u64 get_resource_tiling(Computer* this_, u32* tiles, PackedMips* packed, TileShape* shape, u32* count,
                        u32 first, SubTiling* out);
u64 xg_notimpl_for_test(usize n, void* this_) noexcept;
u64 xg_notimpl_u64_for_test(usize n, void* this_) noexcept;

extern const void* const kLegacyVtbl[9];
extern const void* const kTilingVtbl[XG_EXPECTED_VTBL_SLOTS];
extern const void* const kFullVtbl[XG_EXPECTED_VTBL_SLOTS];
} // namespace proxy::xg

extern "C" proxy::xg::i32 rtc_typed_xg_create_texture_computer(void* p_desc, void** out);
