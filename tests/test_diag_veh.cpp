// R2: mirror of the Rust unit tests in diag_veh.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/diag_veh.h"

using namespace proxy::diagveh;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(diagveh_flags_0x80_is_software_originate) {
  CHECK(exception_flag_names(0x80) == "SOFTWARE_ORIGINATE");
  CHECK(exception_flag_names(0) == "-");
  CHECK(exception_flag_names(0x81) == "NONCONTINUABLE|SOFTWARE_ORIGINATE");
  CHECK(exception_flag_names(0x100).find("UNKNOWN_BITS=0x100") != std::string::npos);
}

TEST(diagveh_classes_for_measured_codes) {
  CHECK(std::string(exception_class(0x80000003u)).starts_with("BREAKPOINT"));
  CHECK(std::string(exception_class(0xE0000001u)).starts_with("APP-DEFINED"));
  CHECK(std::string(exception_class(0xE06D7363u)) == "MSVC_CPP_THROW");
  CHECK(is_fatalish(0x80000003u));
  CHECK(is_fatalish(0xC0000005u));
  CHECK(!is_fatalish(0xE0000001u));
}

TEST(diagveh_levels) {
  CHECK(level_for(0xE0000001u, 1) == Level::Full);
  CHECK(level_for(0xE0000001u, 2) == Level::Full);
  CHECK(level_for(0xE0000001u, 3) == Level::Skip);
  CHECK(level_for(0xE0000001u, 10) == Level::Repeat);
  CHECK(level_for(0xE0000001u, 100) == Level::Repeat);
  CHECK(level_for(0x80000003u, 8) == Level::Full);
  CHECK(level_for(0x80000003u, 9) == Level::Skip);
}

TEST(diagveh_throw_budget_shows_first_eight_then_powers_of_ten) {
  for (u32 c = 1; c <= 8; ++c) CHECK(throw_level(c) == Level::Full);
  CHECK(throw_level(9) == Level::Skip);
  CHECK(throw_level(10) == Level::Repeat);
  CHECK(throw_level(11) == Level::Skip);
  CHECK(throw_level(100) == Level::Repeat);
}

TEST(diagveh_key_table_dedups_by_code_and_stack) {
  KeyTable t;
  CHECK(t.hit(0xE0000001u, 1, 0x10) == std::optional<u32>(1));
  CHECK(t.hit(0xE0000001u, 1, 0x10) == std::optional<u32>(2));
  CHECK(t.hit(0xE0000001u, 2, 0x10) == std::optional<u32>(1));
  CHECK(t.hit(0x80000003u, 1, 0x20) == std::optional<u32>(1));
  CHECK(t.entries().size() == 3);
  CHECK(t.summary(8).find("distinct=3") != std::string::npos);
}

TEST(diagveh_key_table_full_is_reported_not_silent) {
  KeyTable t;
  for (u32 i = 0; i < KeyTable::kMaxKeys; ++i) CHECK(t.hit(0xE0000001u, i, 0).has_value());
  CHECK(!t.hit(0xE0000001u, 99999, 0));
  CHECK(t.dropped() == 1);
}

TEST(diagveh_noisy_code_cannot_starve_the_breakpoint) {
  KeyTable t;
  for (int i = 0; i < 10000; ++i) (void)t.hit(0xE0000001u, 7, 0x10);
  const u32 c = t.hit(0x80000003u, 7, 0x20).value();
  CHECK(level_for(0x80000003u, c) == Level::Full);
}

TEST(diagveh_alloc_class_reads_the_measured_byte) {
  CHECK(alloc_class(0x21) == (std::array<u8, 3>{0, 1, 3}));
  CHECK(alloc_class(0x27) == (std::array<u8, 3>{0, 3, 1}));
  CHECK(alloc_class(0x0C) == (std::array<u8, 3>{1, 0, 3}));
}
#pragma warning(pop)
