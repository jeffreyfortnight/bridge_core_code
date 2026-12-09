// R2: mirror of the Rust unit tests in abi_pages.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/abi_pages.h"

using namespace proxy::abi_pages;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(abi_pages_aligned_numbers_survive_title_roundtrip) {
  for (const usize k : {usize{1}, usize{2}, usize{0x5233}, usize{0x100000 / 16}, (usize{1} << 21) - 1}) {
    const usize n = k * FRAMES_PER_PAGE;
    CHECK(page_number_ok(n));
    CHECK(title_roundtrip(n) == n);
  }
}

TEST(abi_pages_zero_and_unaligned_and_over_ceiling_are_rejected) {
  CHECK(!page_number_ok(0));
  CHECK(!page_number_ok(0x52331));
  CHECK(!page_number_ok(MAX_PAGE_NUMBER + FRAMES_PER_PAGE));
  CHECK(title_roundtrip(MAX_PAGE_NUMBER + FRAMES_PER_PAGE) != MAX_PAGE_NUMBER + FRAMES_PER_PAGE);
}
TEST(abi_pages_generator_stays_inside_the_field_for_a_full_pool) {
  usize first = FRAMES_PER_PAGE;
  usize total = 0;
  for (const usize batch : {usize{99776}, usize{4136}, usize{4136}, usize{4136}, usize{4136}}) {
    for (usize i = 0; i < batch; ++i) {
      const usize n = first + i * FRAMES_PER_PAGE;
      CHECK(page_number_ok(n));
      ++total;
    }
    first += batch * FRAMES_PER_PAGE + FRAMES_PER_PAGE;
  }
  CHECK(total == 99776 + 4 * 4136);
  CHECK(first <= MAX_PAGE_NUMBER);
}

TEST(abi_pages_census_flags_each_defect_once) {
  Census c;
  c.note(16);
  c.note(32);
  c.note(0);
  c.note(17);
  c.note(MAX_PAGE_NUMBER + 16);
  CHECK(c.issued_total == 5);
  CHECK(c.min == 0);
  CHECK(c.max == MAX_PAGE_NUMBER + 16);
  CHECK(c.zero_issued == 1);
  CHECK(c.unaligned == 1);
  CHECK(c.over_ceiling == 1);
  CHECK(c.line().starts_with("PAGENUM min=0x0 max=0x"));
}

TEST(abi_pages_array_kind_covers_the_four_forms) {
  CHECK(classify_words(nullptr, 0) == ArrayKind::AllZero);
  const usize zeros[3] = {0, 0, 0};
  CHECK(classify_words(zeros, 3) == ArrayKind::AllZero);
  const usize filled[3] = {1, 2, 3};
  CHECK(classify_words(filled, 3) == ArrayKind::Filled);
  const usize mixed[3] = {0, 2, 0};
  CHECK(classify_words(mixed, 3) == ArrayKind::Mixed);
  CHECK(ArrayKind::Null != ArrayKind::AllZero);
}
#pragma warning(pop)
