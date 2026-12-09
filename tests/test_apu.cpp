// R2: mirror of the Rust unit tests in typed_apu.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/handlers/apu_x.h"

using namespace proxy::apu;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(apu_error_codes_match_the_header_macros) {
  CHECK(static_cast<u32>(APU_E_HEAP_ALREADY_ALLOCATED) == 0x8ACA0001u);
  CHECK(static_cast<u32>(APU_E_HEAP_NOT_ALLOCATED) == 0x8ACA0002u);
  CHECK(static_cast<u32>(ACP_E_ALREADY_ALLOCATED) == 0x8AC80001u);
}

TEST(apu_shape_contexts_layout_is_the_packed_96_bytes) {
  CHECK(SHAPE_CONTEXTS_BYTES == 24 + 6 * 8 + 6 * 4);
  CHECK(SHAPE_PTR_OFF == 24);
  CHECK(SHAPE_TOKEN_OFF == 72);
}
#pragma warning(pop)

TEST(apu_shape_element_sum) {
  u32 sum = 0;
  for (u32 v : SHAPE_ELEMENT) sum += v;
  CHECK(sum == 336);
}

TEST(apu_console_64k_rounding_covers_the_measured_noncached_split) {
  CHECK(round64k(0) == 0);
  CHECK(round64k(0x226e00) == 0x230000);
  CHECK(round64k(0x228580) == 0x230000);
  CHECK(round64k(0x10000) == 0x10000);
}

TEST(apu_arena_align_split_free_coalesce) {
  Arena a(0x1000, 0x11000);
  const auto x = a.alloc(0x100, 0x1000);
  CHECK(x && *x == 0x1000);
  const auto y = a.alloc(0x10, 4);
  CHECK(y && *y == 0x1100);
  CHECK(a.free(*x));
  CHECK(a.free(*y));
  CHECK(a.bytes_in_use() == 0);
  CHECK(a.free_ranges().size() == 1);
  CHECK(a.free_ranges()[0] == std::make_pair(0x1000u, 0x10000u));
}

TEST(apu_arena_oom_and_rejects) {
  Arena a(0, 0x100);
  CHECK(!a.alloc(0, 4));
  CHECK(!a.alloc(0x100, 3));
  CHECK(!a.alloc(0x200, 4));
  CHECK(a.alloc(0x100, 4).has_value());
  CHECK(!a.alloc(1, 1));
}

TEST(apu_allocation_alignment_is_token_relative) {
  Arena a(0x10000, 0x20000);
  const auto off = a.alloc(0x40, 0x1000);
  CHECK(off && *off % 0x1000 == 0);
  const auto off2 = a.alloc(0x40, 0x1000);
  CHECK(off2 && *off2 == *off + 0x1000);
}
