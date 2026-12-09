// R2: C++ port of proxy/crates/rtc-proxy/src/alloc_info.rs.
#include "proxy/alloc_info.h"

#include "proxy/devwrap_log.h"
#include "proxy/typed_common.h"

#include <cstring>

namespace proxy::alloc_info {
namespace {

constexpr u64 kKib64 = 64ull << 10;
constexpr u64 kMib4 = 4ull << 20;
constexpr u32 kDimensionBuffer = 1;

std::optional<u64> round_up(u64 value, u64 to) noexcept {
  if (to == 0) return std::nullopt;
  if (value > ~0ULL - (to - 1)) return std::nullopt;
  return (value + to - 1) / to * to;
}

bool extended_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_ALLOC_INFO_FORMAT_EXACT");
    return v && *v == "1";
  }();
  return on;
}

std::optional<u64> mul_checked(u64 a, u64 b) noexcept {
  if (a != 0 && b > ~0ULL / a) return std::nullopt;
  return a * b;
}

} // namespace

std::optional<ResourceDesc> resource_desc_read(const void* at) noexcept {
  if (at == nullptr || !devwrap::readable(reinterpret_cast<usize>(at), 56)) return std::nullopt;
  u8 bytes[56];
  std::memcpy(bytes, at, 56);
  return resource_desc_from_bytes(bytes);
}

ResourceDesc resource_desc_from_bytes(const u8* bytes) noexcept {
  const auto u32_at = [&](usize o) {
    u32 v;
    std::memcpy(&v, bytes + o, 4);
    return v;
  };
  const auto u64_at = [&](usize o) {
    u64 v;
    std::memcpy(&v, bytes + o, 8);
    return v;
  };
  const auto u16_at = [&](usize o) {
    u16 v;
    std::memcpy(&v, bytes + o, 2);
    return v;
  };
  ResourceDesc d;
  d.dimension = u32_at(0);
  d.alignment = u64_at(8);
  d.width = u64_at(16);
  d.height = u32_at(24);
  d.depth_or_array_size = u16_at(28);
  d.mip_levels = u16_at(30);
  d.format = u32_at(32);
  d.sample_count = u32_at(36);
  d.sample_quality = u32_at(40);
  d.layout = u32_at(44);
  d.flags = u32_at(48);
  return d;
}

std::optional<ResourceDesc1> resource_desc1_read(const void* at) noexcept {
  if (at == nullptr || !devwrap::readable(reinterpret_cast<usize>(at), 64)) return std::nullopt;
  u8 bytes[64];
  std::memcpy(bytes, at, 64);
  return resource_desc1_from_bytes(bytes);
}

ResourceDesc1 resource_desc1_from_bytes(const u8* bytes) noexcept {
  const ResourceDesc d = resource_desc_from_bytes(bytes);
  ResourceDesc1 out;
  out.dimension = d.dimension;
  out.alignment = d.alignment;
  out.width = d.width;
  out.height = d.height;
  out.depth_or_array_size = d.depth_or_array_size;
  out.mip_levels = d.mip_levels;
  out.format = d.format;
  out.sample_count = d.sample_count;
  out.sample_quality = d.sample_quality;
  out.layout = d.layout;
  out.flags = d.flags;
  for (usize i = 0; i < 3; ++i) {
    u32 v;
    std::memcpy(&v, bytes + 52 + i * 4, 4);
    out.sampler_feedback_mip_region[i] = v;
  }
  return out;
}

ResourceDesc ResourceDesc1::base() const noexcept {
  return ResourceDesc{dimension, alignment, width, height, depth_or_array_size, mip_levels,
                      format, sample_count, sample_quality, layout, flags};
}

std::optional<std::tuple<u64, u64, u64>> texel_block_ex(u32 format, bool extended) noexcept {
  if (extended) {
    switch (format) {
      case 113: return std::tuple<u64, u64, u64>{1, 1, 1};
      case 114: return std::tuple<u64, u64, u64>{2, 1, 1};
      case 116:
      case 117:
      case 118:
      case 119:
      case 120:
      case 189:
      case 191:
        return std::tuple<u64, u64, u64>{4, 1, 1};
      case 190: return std::tuple<u64, u64, u64>{2, 1, 1};
      default: return texel_block(format);
    }
  }
  return texel_block(format);
}

std::optional<std::tuple<u64, u64, u64>> texel_block(u32 format) noexcept {
  using T = std::tuple<u64, u64, u64>;
  if (format >= 1 && format <= 4) return T{16, 1, 1};
  if (format >= 5 && format <= 8) return T{12, 1, 1};
  if (format >= 9 && format <= 14) return T{8, 1, 1};
  if (format >= 15 && format <= 22) return T{8, 1, 1};
  if (format >= 23 && format <= 26) return T{4, 1, 1};
  if (format >= 27 && format <= 32) return T{4, 1, 1};
  if (format >= 33 && format <= 38) return T{4, 1, 1};
  if (format >= 39 && format <= 43) return T{4, 1, 1};
  if (format >= 44 && format <= 47) return T{4, 1, 1};
  if (format >= 48 && format <= 52) return T{2, 1, 1};
  if (format >= 53 && format <= 59) return T{2, 1, 1};
  if (format >= 60 && format <= 65) return T{1, 1, 1};
  if (format == 67) return T{4, 1, 1};
  if (format == 68 || format == 69) return T{4, 2, 1};
  if (format >= 70 && format <= 72) return T{8, 4, 4};
  if (format >= 73 && format <= 75) return T{16, 4, 4};
  if (format >= 76 && format <= 78) return T{16, 4, 4};
  if (format >= 79 && format <= 81) return T{8, 4, 4};
  if (format >= 82 && format <= 84) return T{16, 4, 4};
  if (format == 85 || format == 86) return T{2, 1, 1};
  if (format >= 87 && format <= 93) return T{4, 1, 1};
  if (format >= 94 && format <= 96) return T{16, 4, 4};
  if (format >= 97 && format <= 99) return T{16, 4, 4};
  if (format == 115) return T{2, 1, 1};
  return std::nullopt;
}

std::optional<AllocInfo> for_desc(const ResourceDesc& desc) {
  u64 bytes = 0;
  if (desc.dimension == kDimensionBuffer) {
    bytes = desc.width;
  } else {
    const auto block = texel_block_ex(desc.format, extended_enabled());
    if (!block) return std::nullopt;
    const auto [element, block_w, block_h] = *block;
    u64 depth = 1;
    u64 slices = desc.depth_or_array_size > 0 ? desc.depth_or_array_size : 1;
    if (desc.dimension == 4) {
      depth = desc.depth_or_array_size;
      slices = 1;
    }
    const u64 height = desc.height > 0 ? desc.height : 1;
    u64 chain = 0;
    u64 w = desc.width > 0 ? desc.width : 1;
    u64 h = height;
    u64 d = depth;
    const u32 mip_count = desc.mips() < 32 ? desc.mips() : 32;
    for (u32 i = 0; i < mip_count; ++i) {
      const u64 bw = (w + block_w - 1) / block_w;
      const u64 bh = (h + block_h - 1) / block_h;
      const auto t1 = mul_checked(bw, bh);
      const auto t2 = t1 ? mul_checked(*t1, d) : std::nullopt;
      const auto t3 = t2 ? mul_checked(*t2, element) : std::nullopt;
      if (!t3) return std::nullopt;
      chain += *t3;
      if (w == 1 && h == 1 && d == 1) break;
      w = w >> 1;
      if (w == 0) w = 1;
      h = h >> 1;
      if (h == 0) h = 1;
      d = d >> 1;
      if (d == 0) d = 1;
    }
    const auto t4 = mul_checked(chain, slices);
    const auto t5 = t4 ? mul_checked(*t4, desc.sample_count > 0 ? desc.sample_count : 1) : std::nullopt;
    if (!t5) return std::nullopt;
    bytes = *t5;
  }
  if (bytes == 0) return std::nullopt;
  const u64 minimum = desc.sample_count > 1 ? kMib4 : kKib64;
  const u64 alignment = desc.alignment > minimum ? desc.alignment : minimum;
  if ((alignment & (alignment - 1)) != 0) return std::nullopt;
  const auto size = round_up(bytes, alignment);
  if (!size) return std::nullopt;
  return AllocInfo{*size, alignment};
}

std::optional<AllocInfo> place_descs(const ResourceDesc* descs, usize n, Placement* out, usize out_cap) {
  if (out_cap < n) return std::nullopt;
  u64 total = 0;
  u64 alignment = 1;
  for (usize i = 0; i < n; ++i) {
    const auto one = for_desc(descs[i]);
    if (!one) return std::nullopt;
    const auto offset = round_up(total, one->alignment);
    if (!offset) return std::nullopt;
    out[i] = Placement{*offset, one->alignment, one->size};
    const auto next = mul_checked(*offset, 1);
    (void)next;
    if (one->size > ~0ULL - *offset) return std::nullopt;
    total = *offset + one->size;
    alignment = one->alignment > alignment ? one->alignment : alignment;
  }
  const auto size = round_up(total, kKib64);
  if (!size || *size == 0) return std::nullopt;
  return AllocInfo{*size, alignment};
}

AllocInfo for_descs(const ResourceDesc* descs, usize n) {
  if (n > MAX_DESCS) return FAILED;
  Placement places[MAX_DESCS]{};
  if (const auto answer = place_descs(descs, n, places, n)) return *answer;
  return FAILED;
}
} // namespace proxy::alloc_info
