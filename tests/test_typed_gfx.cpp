// R2: mirror of the Rust unit tests in typed_gfx.rs + typed_gfx_device.rs.
#include "tests/check.h"

#include "proxy/typed_gfx.h"
#include "proxy/typed_gfx_device.h"

#include <cstring>

using namespace proxy::gfx;
using namespace proxy::gfxdev;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(gfx_layout_matches_header) {
  CHECK(sizeof(VmConfig) == 32);
  CHECK(alignof(VmConfig) == 8);
}

TEST(gfx_precedent_max_is_159_375_gib) {
  CHECK(PRECEDENT_MAX == 171127603200ULL);
}

TEST(gfx_fail_mode_does_not_fabricate) {
  const Outcome o = decide(proxy::typed::GfxVm::Fail, std::pair<u64, u64>{1, 2});
  CHECK(o.hr == static_cast<i32>(0x80004001u));
  CHECK(!o.outputs);
  CHECK(std::string(o.grade) == "UNKNOWN");
}

TEST(gfx_precedent_mode_is_labelled) {
  const Outcome o = decide(proxy::typed::GfxVm::Precedent, std::nullopt);
  CHECK(o.hr == 0);
  CHECK(o.outputs && o.outputs->first == PRECEDENT_MIN && o.outputs->second == PRECEDENT_MAX);
  CHECK(std::string(o.grade) == "PRECEDENT");
}

TEST(gfx_alloc_range_requires_data) {
  CHECK(decide(proxy::typed::GfxVm::AllocRange, std::nullopt).hr == static_cast<i32>(0x80004001u));
  const Outcome o = decide(proxy::typed::GfxVm::AllocRange,
                           std::pair<u64, u64>{0x23811360000ULL, 0x23811360000ULL + 0x60000000ULL - 1});
  CHECK(o.hr == 0);
  CHECK(std::string(o.grade) == "HYPOTHESIS");
  CHECK(!decide(proxy::typed::GfxVm::AllocRange, std::pair<u64, u64>{5, 1}).outputs);
}

TEST(gfx_warnings) {
  VmConfig c{};
  c.page_table_4mb_pages = 34;
  c.fb_preserve_bytes = 0x10000000;
  CHECK(input_warnings(c).size() == 2);
  VmConfig c2 = c;
  c2.fb_preserve_bytes = 0xFFFFFFFFu;
  c2.page_table_4mb_pages = 33;
  CHECK(input_warnings(c2).empty());
}
#pragma warning(pop)

TEST(gfxdev_guid_text_matches_known_iids) {
  CHECK(guid_text(IID_ID3D12DEVICE) == "189819f1-1db6-4b57-be54-1821339b85f7");
  CHECK(guid_text(IID_IUNKNOWN) == "00000000-0000-0000-c000-000000000046");
  CHECK(std::string(known_iid_name(IID_ID3D12DEVICE)) == "ID3D12Device");
  const Guid unknown{1, 2, 3, {0, 0, 0, 0, 0, 0, 0, 0}};
  CHECK(std::string(known_iid_name(unknown)).starts_with("unknown-iid"));
}

TEST(gfxdev_params_head_is_prefix_only) {
  u8 b[16]{};
  const u32 v = 0x2a;
  const u32 f = 7;
  std::memcpy(b, &v, 4);
  std::memcpy(b + 4, &f, 4);
  const auto h = decode_params_head(b, 16);
  CHECK(h && h->version == 0x2a && h->process_debug_flags == 7);
  CHECK(!decode_params_head(b, 7));
  CHECK(!decode_params_head(b, 0));
}

TEST(gfxdev_default_mode_is_stub_identical) {
  const DeviceOutcome o = decide(proxy::typed::DeviceMode::Fail, true);
  CHECK(o.hr == static_cast<i32>(0x80004001u));
  CHECK(o.out == OutWrite::Untouched);
  CHECK(std::string(o.grade) == "UNKNOWN");
}

TEST(gfxdev_fail_null_still_fails) {
  const DeviceOutcome o = decide(proxy::typed::DeviceMode::FailNull, true);
  CHECK(o.hr < 0);
  CHECK(o.out == OutWrite::Null);
}

TEST(gfxdev_success_exists_only_as_loudly_labelled_diag) {
  for (const auto m : {proxy::typed::DeviceMode::Tripwire, proxy::typed::DeviceMode::TripwireLog}) {
    const DeviceOutcome o = decide(m, true);
    CHECK(o.hr == 0);
    CHECK(o.out == OutWrite::Tripwire);
    CHECK(std::string(o.grade) == "DIAG-ONLY");
  }
  for (const auto m : {proxy::typed::DeviceMode::Fail, proxy::typed::DeviceMode::FailNull, proxy::typed::DeviceMode::Tripwire,
                       proxy::typed::DeviceMode::TripwireLog}) {
    const DeviceOutcome o = decide(m, false);
    CHECK(o.hr == static_cast<i32>(0x80004001u));
    CHECK(o.out == OutWrite::Untouched);
  }
}
