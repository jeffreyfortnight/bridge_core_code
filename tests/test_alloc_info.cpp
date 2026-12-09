// R2: mirror of the Rust unit tests in alloc_info.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/alloc_info.h"

#include <cstring>

using namespace proxy::alloc_info;

namespace {
ResourceDesc desc(u32 dimension, u64 width, u32 height, u32 format, u16 mips, u32 samples) {
  ResourceDesc d{};
  d.dimension = dimension;
  d.alignment = 0;
  d.width = width;
  d.height = height;
  d.depth_or_array_size = 1;
  d.mip_levels = mips;
  d.format = format;
  d.sample_count = samples;
  d.sample_quality = 0;
  d.layout = 0;
  d.flags = 0;
  return d;
}
constexpr u64 kKib64 = 64ull << 10;
constexpr u64 kMib4 = 4ull << 20;
} // namespace

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(allocinfo_layout_matches_the_header) {
  CHECK(sizeof(ResourceDesc) == 56);
  CHECK(offsetof(ResourceDesc, alignment) == 8);
  CHECK(offsetof(ResourceDesc, width) == 16);
  CHECK(offsetof(ResourceDesc, flags) == 48);
}

TEST(allocinfo_a_buffer_rounds_up_to_64_kib) {
  const auto one = for_desc(desc(1, 174483456, 1, 0, 0, 1));
  CHECK(one.has_value());
  if (!one) return;
  CHECK(one->size == 174522368);
  CHECK(one->size % kKib64 == 0);
  CHECK(one->alignment == kKib64);
}

TEST(allocinfo_a_small_buffer_still_gets_a_full_block) {
  const auto one = for_desc(desc(1, 256, 1, 0, 0, 1));
  CHECK(one && one->size == kKib64 && one->alignment == kKib64);
}

TEST(allocinfo_a_2160p_rgba_texture_counts_its_pixels) {
  const auto one = for_desc(desc(3, 3840, 2160, 28, 1, 1));
  CHECK(one.has_value());
  if (!one) return;
  const u64 pixels = 3840ULL * 2160 * 4;
  CHECK(one->size >= pixels && one->size - pixels < kKib64);
  CHECK(one->size % kKib64 == 0);
  CHECK(one->alignment == kKib64);
}

TEST(allocinfo_a_mip_chain_adds_its_levels) {
  const auto one = for_desc(desc(3, 1024, 1024, 28, 11, 1));
  CHECK(one.has_value());
  if (!one) return;
  const u64 base = 1024ULL * 1024 * 4;
  CHECK(one->size >= base + base / 3);
  CHECK(one->size < base + base / 3 + kKib64 + 1);
}

TEST(allocinfo_a_multisampled_texture_aligns_to_4_mib) {
  const auto one = for_desc(desc(3, 1920, 1080, 28, 1, 4));
  CHECK(one && one->alignment == kMib4);
  CHECK(one && one->size >= 1920ULL * 1080 * 4 * 4);
}

TEST(allocinfo_a_tiny_multisampled_texture_takes_a_whole_4_mib) {
  const auto one = for_desc(desc(3, 1, 1, 28, 1, 4));
  CHECK(one && *one == (AllocInfo{kMib4, kMib4}));
}

namespace {
void check_texel(u32 format, u64 e, u64 w, u64 h, bool extended = false) {
  const auto t = extended ? texel_block_ex(format, true) : texel_block(format);
  CHECK(t.has_value());
  if (t) CHECK(std::get<0>(*t) == e && std::get<1>(*t) == w && std::get<2>(*t) == h);
}
} // namespace

TEST(allocinfo_texture_formats_match_the_header) {
  check_texel(4, 16, 1, 1);
  check_texel(7, 12, 1, 1);
  check_texel(16, 8, 1, 1);
  check_texel(34, 4, 1, 1);
  check_texel(54, 2, 1, 1);
  check_texel(60, 1, 1, 1);
  check_texel(87, 4, 1, 1);
  check_texel(115, 2, 1, 1);
  CHECK(!texel_block(66));
  CHECK(!texel_block(103));
}

TEST(allocinfo_block_compressed_formats_match_the_header) {
  check_texel(71, 8, 4, 4);
  check_texel(74, 16, 4, 4);
  check_texel(77, 16, 4, 4);
  check_texel(80, 8, 4, 4);
  check_texel(83, 16, 4, 4);
  check_texel(95, 16, 4, 4);
  check_texel(98, 16, 4, 4);
}
#pragma warning(pop)

TEST(allocinfo_a_bc_texture_counts_bytes_per_block) {
  CHECK(for_desc(desc(3, 1024, 1024, 71, 1, 1))->size == 512 * 1024);
  CHECK(for_desc(desc(3, 1024, 1024, 98, 1, 1))->size == 1024 * 1024);
}

TEST(allocinfo_a_1024_texture_uses_its_texel_size) {
  CHECK(for_desc(desc(3, 1024, 1024, 34, 1, 1))->size == 4 * 1024 * 1024);
  CHECK(for_desc(desc(3, 1024, 1024, 61, 1, 1))->size == 1024 * 1024);
}

TEST(allocinfo_a_full_mip_chain_stops_at_one_pixel) {
  CHECK(for_desc(desc(3, 8, 8, 71, 0, 1))->size == kKib64);
}

TEST(allocinfo_an_unknown_format_is_a_documented_failure_not_a_guess) {
  CHECK(!for_desc(desc(3, 64, 64, 9999, 1, 1)));
  const ResourceDesc d = desc(3, 64, 64, 9999, 1, 1);
  CHECK(for_descs(&d, 1) == FAILED);
  CHECK(FAILED.size == ~0ULL);
}

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(allocinfo_gdkx_extended_formats_are_factual_and_opt_in) {
  CHECK(!texel_block(118));
  for (const u32 f : {116u, 117u, 118u, 119u, 120u, 189u, 191u}) check_texel(f, 4, 1, 1, true);
  check_texel(113, 1, 1, 1, true);
  check_texel(114, 2, 1, 1, true);
  check_texel(190, 2, 1, 1, true);
  CHECK(!texel_block_ex(9999, true));
}
#pragma warning(pop)

TEST(allocinfo_an_empty_description_fails) {
  CHECK(!for_desc(desc(1, 0, 1, 0, 0, 1)));
}

TEST(allocinfo_several_descriptions_stack_at_the_larger_alignment) {
  const ResourceDesc a = desc(3, 3840, 2160, 28, 1, 1);
  const ResourceDesc b = desc(3, 1920, 1080, 28, 1, 4);
  const ResourceDesc both[] = {a, b};
  const AllocInfo total = for_descs(both, 2);
  const u64 first = for_desc(a)->size;
  CHECK(total.alignment == kMib4);
  CHECK(total.size >= ((first + kMib4 - 1) / kMib4) * kMib4 + for_desc(b)->size);
}

TEST(allocinfo_the_failure_sentinel_has_a_nonzero_high_word) {
  CHECK((FAILED.size >> 32) != 0);
}

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(allocinfo_desc1_layout_matches_the_gdkx_header) {
  u8 bytes[64]{};
  const u32 dim = 3;
  const u64 w = 3840;
  const u32 h = 2160;
  const u32 fmt = 28;
  const u32 region0 = 7;
  std::memcpy(bytes + 0, &dim, 4);
  std::memcpy(bytes + 16, &w, 8);
  std::memcpy(bytes + 24, &h, 4);
  std::memcpy(bytes + 32, &fmt, 4);
  std::memcpy(bytes + 52, &region0, 4);
  const ResourceDesc1 d = resource_desc1_from_bytes(bytes);
  CHECK(sizeof(ResourceDesc1) == 64);
  CHECK(d.base().dimension == 3);
  CHECK(d.base().width == 3840);
  CHECK(d.base().height == 2160);
  CHECK(d.base().format == 28);
  CHECK(d.sampler_feedback_mip_region[0] == 7);
}
#pragma warning(pop)

TEST(allocinfo_a_single_description_starts_at_zero) {
  const ResourceDesc d = desc(1, 4096, 1, 0, 0, 1);
  Placement places[1]{};
  const auto total = place_descs(&d, 1, places, 1);
  CHECK(total.has_value());
  CHECK(places[0] == (Placement{0, kKib64, kKib64}));
  CHECK(total && *total == (AllocInfo{kKib64, kKib64}));
}

TEST(allocinfo_each_placement_lands_on_its_own_alignment) {
  const ResourceDesc a = desc(3, 3840, 2160, 28, 1, 1);
  const ResourceDesc b = desc(3, 1920, 1080, 28, 1, 4);
  const ResourceDesc both[] = {a, b};
  Placement places[2]{};
  const auto total = place_descs(both, 2, places, 2);
  CHECK(total.has_value());
  CHECK(places[0].offset == 0);
  CHECK(places[0].size % kKib64 == 0);
  CHECK(places[1].offset % kMib4 == 0);
  CHECK(places[1].offset >= places[0].size);
  CHECK(total && total->size == places[1].offset + places[1].size);
  CHECK(total && total->alignment == kMib4);
}

TEST(allocinfo_a_short_placement_slice_is_refused) {
  const ResourceDesc both[] = {desc(1, 64, 1, 0, 0, 1), desc(1, 64, 1, 0, 0, 1)};
  Placement places[1]{};
  CHECK(!place_descs(both, 2, places, 1));
}

TEST(allocinfo_more_descriptions_than_the_slot_answers_are_refused) {
  const ResourceDesc one = desc(1, 64, 1, 0, 0, 1);
  ResourceDesc many[MAX_DESCS + 1];
  for (auto& d : many) d = one;
  CHECK(for_descs(many, MAX_DESCS + 1) == FAILED);
}
