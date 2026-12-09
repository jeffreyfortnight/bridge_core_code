// R2: mirror of the Rust unit tests in typed_root_sig.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/typed_root_sig.h"

using namespace proxy::rootsig;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(rootsig_layout_matches_the_versioned_desc) {
  CHECK(sizeof(VersionedDesc) == 48);
  CHECK(offsetof(VersionedDesc, desc) == 8);
  CHECK(offsetof(VersionedDesc, desc) + offsetof(RootSignatureDesc, flags) == 0x28);
}

TEST(rootsig_console_bits_are_dropped_and_the_rest_kept) {
  const auto m1 = mask_console_flags(0x03000000u);
  CHECK(m1.first == 0x00000000u && m1.second == 0x03000000u);
  const auto m2 = mask_console_flags(0x00000001u);
  CHECK(m2.first == 0x00000001u && m2.second == 0u);
  const auto m3 = mask_console_flags(0x03000201u);
  CHECK(m3.first == 0x00000201u && m3.second == 0x03000000u);
  const auto m4 = mask_console_flags(0);
  CHECK(m4.first == 0u && m4.second == 0u);
  CHECK(CONSOLE_FLAG_MASK == 0xFF000000u);
}
#pragma warning(pop)
