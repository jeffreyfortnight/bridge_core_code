#include "tests/check.h"

#include "core/config.h"
#include "loader/proxy_bridge.h"
#include "proxy/abi.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

TEST(proxy_abi_layout_matches_the_rust_wire_contract) {
  static_assert(sizeof(proxy::Sample) == 48);
  static_assert(sizeof(proxy::Slot) == 3144);
  static_assert(sizeof(proxy::Info) == 24);
  CHECK(true);
}

TEST(proxy_bridge_dumps_pargs_from_a_resolved_table) {
  std::vector<proxy::Slot> slots(1);
  slots[0].name = "Foo";
  slots[0].calls.store(2);
  slots[0].samples[0].args[0].store(7);
  proxy::Info info{};
  info.abi = proxy::ABI_VERSION;
  info.n = 1;
  info.module = "mod";
  info.slots = slots.data();
  std::string text;
  loader::ProxyBridge::dump_args("m", info, text);
  CHECK(text.find("PARGS module=m symbol=Foo calls=2 n=0 a=0x7,0x0,0x0,0x0 caller_rva=0x0 ret=0x0") !=
        std::string::npos);
  CHECK(text.find("PARGS module=m symbol=Foo calls=2 n=1 a=0x0,") != std::string::npos);
}

TEST(proxy_bridge_needs_a_module_list) {
  const core::Config empty;
  CHECK(!loader::ProxyBridge::from_config(empty));

  const fs::path path("r1-bridge-test.toml");
  {
    std::ofstream out(path);
    out << "[proxy]\nmodules = \"r1_nope\"\n";
  }
  const auto config = core::Config::load(path.wstring().c_str());
  CHECK(config.has_value());
  if (config) {
    auto bridge = loader::ProxyBridge::from_config(*config);
    CHECK(bridge.has_value());
    if (bridge) {
      std::string text;
      bridge->tick(1.0, text);
      CHECK(text.empty());
      bridge->tick(3.0, text);
      CHECK(text.find("PMISS module=r1_nope dll=r1_nope.dll") != std::string::npos);
      text.clear();
      bridge->tick(3.1, text); // reported once, not per tick
      CHECK(text.empty());
    }
  }
  std::error_code ec;
  fs::remove(path, ec);
}
