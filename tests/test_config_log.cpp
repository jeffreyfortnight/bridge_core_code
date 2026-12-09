#include "tests/check.h"

#include "core/config.h"
#include "core/log.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

TEST(config_toml_subset_and_defaults) {
  namespace fs = std::filesystem;
  const fs::path path("r1-config-test.toml");
  {
    std::ofstream out(path);
    out << "# comment\n[target]\nexe = \"game.exe\" # trailing comment\n"
        << "preflight_gib = 0x10\nflag = false\n[empty]\nx = 1\n";
  }

  const auto config = core::Config::load(path.wstring().c_str());
  CHECK(config.has_value());
  if (config) {
    CHECK(config->get("target", "exe") == std::string("game.exe"));
    CHECK(config->get_u64("target", "preflight_gib") == 16u);
    CHECK(!config->get_bool("target", "flag", true));
    CHECK(config->get_bool("target", "missing", true));
    CHECK(!config->get("missing", "x"));
    CHECK(!config->get_u64("target", "exe"));
    CHECK(config->get_u64("empty", "x") == 1u);
    CHECK(config->section("target").size() == 3);
    CHECK(config->section("missing").empty());
  }
  std::error_code ec;
  fs::remove(path, ec);
}

TEST(log_sink_writes_level_prefix) {
  namespace fs = std::filesystem;
  const fs::path dir("r1-log-test");
  core::log::init(dir.wstring().c_str());
  core::log::line(core::log::Level::Warn, "marker %d", 42);
  core::log::shutdown();

  std::ifstream in(dir / "bridge.log");
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  CHECK(text.find("W marker 42\n") != std::string::npos);
  std::error_code ec;
  fs::remove_all(dir, ec);
}
