// R2: mirror of the Rust unit tests in typed_xmem_phys.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/page_pool.h"
#include "proxy/typed_xmem_phys.h"

using namespace proxy::xmem_phys;

namespace {
proxy::xmem::Region reg(usize base, usize size, u64 flags) {
  return proxy::xmem::Region{base, size, flags, 0x20402000, 0x2000};
}
} // namespace

TEST(xmem_phys_region_lookup_is_half_open) {
  const std::vector<proxy::xmem::Region> rs = {reg(0x10000000, 0x1000, 0x21), reg(0x20000000, 0x2000, 0x3)};
  const auto a = find_region(0x10000000, rs);
  CHECK(a && a->second == 0);
  const auto b = find_region(0x10000FFF, rs);
  CHECK(b && b->second == 0xFFF);
  CHECK(!find_region(0x10001000, rs));
  const auto c = find_region(0x20001000, rs);
  CHECK(c && c->first.xmem_flags == 0x3);
  CHECK(!find_region(0, rs));
  const std::vector<proxy::xmem::Region> empty;
  CHECK(!find_region(0x5, empty));
}

TEST(xmem_phys_region_description_decodes_flags) {
  const std::vector<proxy::xmem::Region> rs = {reg(0x10000000, 0x600000000ULL, 0x21)};
  const std::string d = describe_region(0x10000000 + 0x20000, rs);
  CHECK(d.find("off=0x20000") != std::string::npos);
  CHECK(d.find("CPU|MAPPABLE") != std::string::npos);
  CHECK(describe_region(1, rs) == "NOT_in_any_recorded_region");
}

TEST(xmem_phys_preview_marks_truncation) {
  CHECK(preview_words({1, 2}, 2) == "[0x1,0x2]");
  CHECK(preview_words({1, 2}, 100) == "[0x1,0x2 ... +98 more]");
  CHECK(preview_words({}, 0) == "[]");
}

TEST(xmem_phys_every_wrapper_fails_honestly) {
  const std::pair<i32, u32> expected(0, proxy::typed::ERROR_NOT_SUPPORTED);
  CHECK(fail_outcome() == expected);
}

TEST(xmem_phys_read_words_never_reads_unreadable_memory) {
  CHECK(read_words(0, 5, 8).empty());
}

TEST(xmem_phys_race_spans_merge_adjacent_pages_and_keep_gaps) {
  const usize base = 0x2000000000ULL;
  const usize p = proxy::page_pool::PAGE;
  const std::vector<usize> vas = {base + 2 * p, base + p, base, base, base + 5 * p, base + 6 * p};
  const auto spans = race_spans_for_test(vas);
  CHECK(spans.size() == 2);
  if (spans.size() == 2) {
    using Span = std::tuple<usize, usize, usize>;
    CHECK(spans[0] == Span(base, base + 3 * p, 3));
    CHECK(spans[1] == Span(base + 5 * p, base + 7 * p, 2));
  }
}
