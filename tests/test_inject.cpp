#include "tests/check.h"

#include "core/config.h"
#include "loader/inject.h"

#include <windows.h>

#include <array>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

TEST(inject_pe_probe_accepts_only_x64_images) {
  std::array<core::u8, 0x100> image{};
  image[0] = 'M';
  image[1] = 'Z';
  image[0x3C] = 0x80;
  const char signature[4] = {'P', 'E', 0, 0};
  std::memcpy(image.data() + 0x80, signature, 4);
  image[0x84] = 0x64; // machine 0x8664 (little-endian) = x64
  image[0x85] = 0x86;
  CHECK(loader::is_x64_pe(image));

  image[0x84] = 0x4C; // 0x014C = i386
  image[0x85] = 0x01;
  CHECK(!loader::is_x64_pe(image));

  image[0x3C] = 0xFF; // e_lfanew points past the buffer
  CHECK(!loader::is_x64_pe(image));
  CHECK(!loader::is_x64_pe(core::span<const core::u8>{}));
}

TEST(inject_expands_only_known_environment_names) {
  SetEnvironmentVariableW(L"RTC_R1_TEST", L"7");
  CHECK(loader::expand_env("a%RTC_R1_TEST%b") == "a7b");
  CHECK(loader::expand_env("%RTC_R1_TEST_MISSING%") == "");
  CHECK(loader::expand_env("%RTC_R1_TEST_MISSING") == "%RTC_R1_TEST_MISSING");
  SetEnvironmentVariableW(L"RTC_R1_TEST", nullptr);
}

TEST(inject_proxy_files_prefers_dll_overrides_and_falls_back_to_modules) {
  const fs::path path("r1-inject-test.toml");
  {
    std::ofstream out(path);
    out << "[proxy]\nmodules = \"a, b\"\na = \"z.dll\"\n";
  }
  const auto with_override = core::Config::load(path.wstring().c_str());
  CHECK(with_override.has_value());
  if (with_override) {
    const auto files = loader::proxy_files(*with_override);
    CHECK(files.size() == 1);
    CHECK(files[0] == "z.dll");
  }

  {
    std::ofstream out(path);
    out << "[proxy]\nmodules = \"b, a, a\"\n";
  }
  const auto by_alias = core::Config::load(path.wstring().c_str());
  CHECK(by_alias.has_value());
  if (by_alias) {
    const auto files = loader::proxy_files(*by_alias);
    CHECK(files.size() == 2);
    CHECK(files[0] == "a.dll");
    CHECK(files[1] == "b.dll");
  }
  std::error_code ec;
  fs::remove(path, ec);
}

TEST(inject_explains_only_dll_load_faults) {
  CHECK(loader::explain_exit(0xC0000135) != nullptr);
  CHECK(loader::explain_exit(0xC0000005) != nullptr);
  CHECK(loader::explain_exit(0x887A0001) == nullptr);
  CHECK(loader::explain_exit(0) == nullptr);
}
