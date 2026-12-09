// R2: mirror of the Rust unit tests in typed_gfx_extra.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/handlers/gfx_extra.h"

using namespace proxy::xg;

namespace {
ResourceDesc bc1_desc() {
  ResourceDesc d{};
  d.dimension = 3;
  d.width = 512;
  d.height = 512;
  d.depth_or_array = 1;
  d.mip_levels = 1;
  d.format = 71;
  d.sample_count = 1;
  d.layout = 0x10a;
  d.misc_flags = 0x300000;
  return d;
}
void init_computer(Computer& c, const ResourceDesc& d) {
  c.vtbl = kTilingVtbl;
  c.refs.store(1, std::memory_order_seq_cst);
  c.desc = d;
}
} // namespace

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(xg_header_contract_puts_get_resource_tiling_at_plus_0x50) {
  CHECK(XG_EXPECTED_VTBL_SLOTS == 14);
  CHECK(XG_SLOT_GET_RESOURCE_TILING * sizeof(usize) == 0x50);
}

TEST(xg_legacy_table_stays_nine_slots_for_ab) {
  CHECK(sizeof(kLegacyVtbl) / sizeof(kLegacyVtbl[0]) == 9);
}

TEST(xg_exact_format_and_thin_block_vectors) {
  const auto f65 = format_info_exact(65);
  CHECK(f65 && std::get<0>(*f65) == 1 && std::get<1>(*f65) == 1 && std::get<2>(*f65) == 1);
  const auto f71 = format_info_exact(71);
  CHECK(f71 && std::get<0>(*f71) == 8 && std::get<1>(*f71) == 4 && std::get<2>(*f71) == 4);
  CHECK(!format_info_exact(1000));
  CHECK(thin_block(16, 1, 1) == (std::array<usize, 3>{256, 256, 1}));
  CHECK(thin_block(16, 8, 1) == (std::array<usize, 3>{128, 64, 1}));
  CHECK(thin_block(16, 4, 1) == (std::array<usize, 3>{128, 128, 1}));
}

TEST(xg_full_table_uses_header_return_kinds) {
  CHECK(xg_notimpl_u64_for_test(3, nullptr) == 0);
  CHECK(xg_notimpl_for_test(3, nullptr) == 0x80004001ULL);
}
#pragma warning(pop)

TEST(xg_bc1_512_plan_matches_the_derived_64kb_shape) {
  const ResourceDesc d = bc1_desc();
  const auto p = tiling_plan(d);
  CHECK(p.has_value());
  if (!p) return;
  CHECK(p->shape == (TileShape{512, 256, 1}));
  CHECK(p->tiles == 2);
  CHECK(p->count == 1);
  CHECK(p->entries[0] == (SubTiling{1, 2, 1, 0}));
  CHECK(std::string(p->grade) == "DERIVED");
}

TEST(xg_exact_a8_plan_matches_the_failed_producer) {
  ResourceDesc d = bc1_desc();
  d.height = 1024;
  d.format = 65;
  const auto p = tiling_plan_inner(d, true, false);
  CHECK(p.has_value());
  if (!p) return;
  CHECK(p->shape == (TileShape{256, 256, 1}));
  CHECK(p->tiles == 8);
  CHECK(p->entries[0] == (SubTiling{2, 4, 1, 0}));
  CHECK(std::string(p->grade) == "DERIVED");
  ResourceDesc bad = d;
  bad.format = 1000;
  CHECK(!tiling_plan_inner(bad, true, false));
}

TEST(xg_tiling_writes_every_out_parameter) {
  const ResourceDesc d = bc1_desc();
  Computer c; init_computer(c, d);
  u32 tiles = 0;
  PackedMips packed{};
  TileShape shape{};
  u32 count = 16;
  SubTiling entries[16]{};
  const u64 hr = get_resource_tiling(&c, &tiles, &packed, &shape, &count, 0, entries);
  CHECK(hr == 0);
  CHECK(tiles == 2);
  CHECK(packed.standard == 1);
  CHECK(shape == (TileShape{512, 256, 1}));
  CHECK(count == 1);
  CHECK(entries[0] == (SubTiling{1, 2, 1, 0}));
}

TEST(xg_tiling_with_unwritable_out_is_an_honest_failure) {
  const ResourceDesc d = bc1_desc();
  Computer c; init_computer(c, d);
  u32 count = 16;
  const u64 hr = get_resource_tiling(&c, nullptr, nullptr, nullptr, &count, 0, nullptr);
  CHECK(hr == 0x80070057ULL);
  CHECK(count == 0);
}

TEST(xg_copy_plan_counts_whole_rows_and_tail) {
  using Plan = std::tuple<usize, usize, usize>;
  CHECK(copy_plan(0x8000, 0x100) == Plan(0x8000, 128, 0));
  CHECK(copy_plan(0x8010, 0x100) == Plan(0x8000, 128, 0x10));
  CHECK(copy_plan(0x80, 0x100) == Plan(0x80, 0, 0));
  CHECK(copy_plan(0x8000, 0) == Plan(0x8000, 0, 0));
}

TEST(xg_copy_plan_never_exceeds_the_input) {
  for (usize total : {0u, 1u, 0xFFu, 0x100u, 0x8000u, 0x8010u}) {
    for (usize row : {0u, 1u, 0x100u, 0x1000u}) {
      const auto [n, rows, tail] = copy_plan(total, row);
      CHECK(n + tail <= total);
      if (row != 0 && total >= row) {
        CHECK(n == rows * row);
      } else {
        CHECK(n == total && rows == 0);
      }
    }
  }
}

TEST(xg_full_mode_splits_the_mip_tail) {
  ResourceDesc d = bc1_desc();
  d.width = 256;
  d.height = 256;
  d.depth_or_array = 32;
  d.mip_levels = 9;
  d.format = 83;
  const auto baseline = tiling_plan_inner(d, true, false);
  CHECK(baseline && baseline->packed.standard == 9 && baseline->packed.packed == 0 && baseline->count == 9);
  const auto full = tiling_plan_inner(d, true, true);
  CHECK(full.has_value());
  if (!full) return;
  CHECK(full->standard == 1);
  CHECK(full->packed_mips == 8);
  CHECK(full->packed.standard == 1);
  CHECK(full->packed.packed == 8);
  CHECK(full->count == 1);
  CHECK(full->packed.start == 1);
  CHECK(full->packed.tiles == 8);
}

TEST(xg_full_layout_uses_factual_bytes_and_header_offsets) {
  ResourceDesc d = bc1_desc();
  d.width = 2048;
  d.height = 2048;
  d.format = 65;
  d.layout = 0x100;
  const auto l = full_layout(d);
  CHECK(l.has_value());
  if (!l) return;
  CHECK(l->size_bytes == (4u << 20));
  CHECK(l->base_alignment_bytes == (64u << 10));
  CHECK(l->plane[0].bytes_per_element == 1);
  CHECK(l->plane[0].standard_mip_count == 1);
  CHECK(l->plane[0].mip_tail_mip_count == 0);
}
