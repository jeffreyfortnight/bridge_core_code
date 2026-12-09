// R2: mirror of the Rust unit tests in page_pool.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/page_pool.h"

using namespace proxy::page_pool;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(page_pool_page_is_sixteen_frames) {
  CHECK(FRAMES == 16);
  CHECK(PAGE == 0x10000);
}
#pragma warning(pop)

TEST(page_pool_page_numbers_are_multiples_of_sixteen) {
  for (usize i = 0; i < 64; ++i) {
    const usize n = FRAMES + i * FRAMES;
    CHECK(n % FRAMES == 0);
    CHECK(n >> 4 < (usize{1} << 21));
  }
}

TEST(page_pool_default_layout_uses_the_home_index) {
  const u8 free4[4] = {0, 0, 0, 0};
  CHECK(choose_index(4, free4, 4, 3, std::nullopt) == std::optional<usize>(3));
  const u8 used0[4] = {1, 0, 0, 0};
  CHECK(choose_index(4, used0, 4, 0, std::nullopt) == std::optional<usize>(1));
}

TEST(page_pool_aligned_layout_prefers_the_reservation_offset) {
  const u8 free4[4] = {0, 0, 0, 0};
  CHECK(choose_index(4, free4, 4, 0, 2) == std::optional<usize>(2));
  const u8 used2[4] = {0, 0, 1, 0};
  CHECK(choose_index(4, used2, 4, 0, 2) == std::optional<usize>(0));
  CHECK(choose_index(4, free4, 4, 0, 9) == std::optional<usize>(0));
}

TEST(page_pool_a_full_section_refuses_instead_of_overwriting) {
  const u8 full[2] = {1, 1};
  CHECK(!choose_index(2, full, 2, 0, 1));
}

TEST(page_pool_bind_is_stable_across_later_mappings) {
  usize out[4]{};
  CHECK(allocate(4, out).has_value());
  const auto b1 = bind(out[1], 3);
  CHECK(b1 && b1->second == 3);
  const auto b2 = bind(out[1], 0);
  CHECK(b2 && b2->second == 3);
  const auto b3 = bind(out[2], 0);
  CHECK(b3 && b3->second == 0);
}

TEST(page_pool_aligned_runs_win_over_another_pages_home) {
  usize out[8]{};
  CHECK(allocate(8, out).has_value());
  for (const auto [token_start, desired_start] : {std::pair<usize, usize>{0, 4}, {4, 0}}) {
    for (usize i = 0; i < 4; ++i) {
      const auto b = bind(out[token_start + i], desired_start + i);
      CHECK(b && b->second == desired_start + i);
    }
  }
}

TEST(page_pool_sections_are_created_lazily_and_are_per_allocation) {
  usize a[2]{};
  usize b[2]{};
  CHECK(allocate(2, a).has_value());
  CHECK(allocate(2, b).has_value());
  const auto ba = bind(a[0], std::nullopt);
  const auto bb = bind(b[0], std::nullopt);
  CHECK(ba && bb);
  if (!ba || !bb) return;
  CHECK(ba->first != bb->first);
  CHECK(ba->second == 0);
  CHECK(bb->second == 0);
  const auto ba1 = bind(a[1], std::nullopt);
  CHECK(ba1 && ba1->first == ba->first);
  const auto la1 = lookup(a[1]);
  CHECK(la1 && la1->first == ba->first);
}
