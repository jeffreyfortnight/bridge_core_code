#include "tests/check.h"

#include "loader/crash.h"

#include <cstring>

TEST(crash_describe_uses_image_offsets_then_raw_hex) {
  char buffer[128] = {};
  const core::u64 base = 0x140000000;
  CHECK(std::strcmp(loader::describe_address(base + 0x1234, base, buffer, sizeof buffer), "IMG+0x1234") == 0);
  loader::describe_address(0x1000, 0, buffer, sizeof buffer);
  CHECK(std::strcmp(buffer, "0x1000") == 0);
}
