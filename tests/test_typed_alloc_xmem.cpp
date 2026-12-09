// R2: mirror of the Rust unit tests in typed_alloc_xmem.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/typed_alloc_xmem.h"

#include <windows.h>

#ifdef ERROR_NOT_SUPPORTED
#undef ERROR_NOT_SUPPORTED
#endif
#ifdef ERROR_NOT_FOUND
#undef ERROR_NOT_FOUND
#endif
#ifdef ERROR_INVALID_PARAMETER
#undef ERROR_INVALID_PARAMETER
#endif

using namespace proxy::xmem;

namespace {
constexpr usize kGib24 = 0x60000000;
constexpr u32 kType = 0x20402000;
proxy::typed::Policy default_pol() { return proxy::typed::Policy{}; }
} // namespace

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(xmem_type_from_trace_decomposes) {
  CHECK(kType == (MEM_RESERVE | MEM_64K_PAGES));
}
#pragma warning(pop)

TEST(xmem_both_traced_calls_translate_to_plain_reserve) {
  for (const u64 flags : {0x21ULL, 0x3ULL}) {
    const Translation t = translate(kGib24, kType, flags, 0x04, default_pol());
    CHECK(t.decision.call);
    CHECK(t.decision.alloc_type == MEM_RESERVE);
    CHECK(t.decision.protect == 0x04);
    CHECK(t.dropped_type_bits == MEM_64K_PAGES);
    CHECK(t.undecoded_xmem_bits == 0);
  }
}

TEST(xmem_high_protection_bits_are_reported_not_hidden) {
  const Translation t = translate(kGib24, kType, 0x21, 0x2404, default_pol());
  CHECK(t.decision.call && t.decision.alloc_type == MEM_RESERVE && t.decision.protect == 0x04);
  CHECK(t.dropped_type_bits == MEM_64K_PAGES);
  CHECK(t.dropped_prot_bits == 0x2400);
  bool found = false;
  for (const std::string& n : t.notes)
    if (n.find("high bits") != std::string::npos) found = true;
  CHECK(found);
}

TEST(xmem_invalid_protection_is_rejected_not_invented) {
  CHECK(!translate(kGib24, kType, 0x21, 0, default_pol()).decision.call);
  CHECK(!translate(kGib24, kType, 0x21, 0x06, default_pol()).decision.call);
}

TEST(xmem_page64k_reject_policy) {
  proxy::typed::Policy pol = default_pol();
  pol.page64k = proxy::typed::Page64k::Reject;
  const Translation t = translate(kGib24, kType, 0x21, 0x04, pol);
  CHECK(!t.decision.call && t.decision.error == proxy::typed::ERROR_NOT_SUPPORTED);
}

TEST(xmem_unknown_and_unsupported_type_bits_rejected) {
  const proxy::typed::Policy pol = default_pol();
  CHECK(!translate(1, MEM_RESERVE | 0x00000001u, 1, 4, pol).decision.call);
  CHECK(!translate(1, MEM_RESET, 1, 4, pol).decision.call);
  const Translation ph = translate(0xB90000, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, 1, 4, pol);
  CHECK(ph.decision.call && (ph.decision.alloc_type & MEM_RESERVE_PLACEHOLDER) != 0);
  const Translation rp = translate(0xA00000, MEM_RESERVE | MEM_REPLACE_PLACEHOLDER, 3, 0x1004, pol);
  CHECK(rp.decision.call && (rp.decision.alloc_type & MEM_REPLACE_PLACEHOLDER) != 0);
  CHECK(!translate(0, MEM_RESERVE, 1, 4, pol).decision.call);
}

TEST(xmem_precedent_mode_checks) {
  proxy::typed::Policy pol = default_pol();
  pol.xmem_flags = proxy::typed::XmemFlagsMode::Precedent;
  CHECK(translate(kGib24, kType, 0x21, 4, pol).decision.call);
  CHECK(translate(kGib24, kType, 0x03, 4, pol).decision.call);
  CHECK(!translate(kGib24, kType | MEM_COMMIT, 0x21, 4, pol).decision.call);
  const Translation t = translate(kGib24, kType, 0x11, 4, pol);
  CHECK(!t.decision.call && t.decision.error == proxy::typed::ERROR_NOT_FOUND);
}

TEST(xmem_undecoded_xmem_bits_are_surfaced) {
  const Translation t = translate(kGib24, kType, 0x21 | (1ULL << 8), 4, default_pol());
  CHECK(t.undecoded_xmem_bits == (1ULL << 8));
  bool found = false;
  for (const std::string& n : t.notes)
    if (n.find("undecoded") != std::string::npos) found = true;
  CHECK(found);
}

TEST(xmem_region_span) {
  clear_regions_for_test();
  CHECK(!regions_span());
  CHECK(record_region(Region{0x10000000, 0x1000, 0, 0, 0}));
  CHECK(record_region(Region{0x30000000, 0x2000, 0, 0, 0}));
  const auto span = regions_span();
  CHECK(span && span->first == 0x10000000 && span->second == 0x30001FFF);
  CHECK(!record_region(Region{0, 1, 0, 0, 0}));
  clear_regions_for_test();
}

TEST(xmem_the_enclosing_reservation_is_the_largest_region) {
  const std::vector<Region> regions = {
      Region{0x274697B0000ULL, 0x0B900000, 0, 0, 0},
      Region{0x274697B0000ULL, 0x00A00000, 0, 0, 0},
      Region{0x2746A2B0000ULL, 0x01B00000, 0, 0, 0},
      Region{0x2746BDB0000ULL, 0x02F00000, 0, 0, 0},
  };
  const auto hit = largest_region_containing(0x2746A2B0000ULL, regions);
  CHECK(hit && hit->first == 0x274697B0000ULL && hit->second == 0x0B900000);
  CHECK(!largest_region_containing(0x274697B0000ULL + 0x0B900000ULL, regions));
  CHECK(!largest_region_containing(0, regions));
}

TEST(xmem_placeholder_protection_probe) {
  const auto f = virtual_alloc2();
  CHECK(f != nullptr);
  if (f == nullptr) return;
  const usize size = 1u << 20;
  void* p = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), nullptr, size,
              MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, nullptr, 0);
  CHECK(p != nullptr);
  if (p == nullptr) return;
  DWORD old = 0;
  const BOOL ok = VirtualProtect(p, size, PAGE_READWRITE, &old);
  const u32 vp_err = ok == 0 ? GetLastError() : 0;
  std::printf("placeholder reprotect ok=%d err=%u\n", static_cast<int>(ok), vp_err);
  CHECK(ok == 0);
  VirtualFree(p, 0, MEM_RELEASE);
}
