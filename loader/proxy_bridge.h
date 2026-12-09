#pragma once
#include "core/config.h"
#include "proxy/abi.h"

#include <optional>
#include <string>
#include <vector>

// R1: port of rtc-layer/src/proxy_bridge.rs. Reads rtc_proxy_info() from every
// configured proxy DLL and produces the PROXY/PFIRST/PT lines the layer logs.
namespace loader {
class ProxyBridge {
 public:
  [[nodiscard]] static std::optional<ProxyBridge> from_config(const core::Config& config);

  // Appends at most one PMISS/PERR/PROXY/PFIRST/PT line per module this tick.
  void tick(double seconds, std::string& out);

  // Appends the PARGS dump (Rust `dump_args`) for every resolved table.
  void dump_args(std::string& out);
  static void dump_args(const char* alias, const proxy::Info& info, std::string& out);

 private:
  struct Mod {
    std::string alias;
    std::string dll;
    std::wstring wide;
    const proxy::Info* info = nullptr;
    bool announced = false;
    bool bad_abi = false;
    bool missing = false;
    std::vector<bool> seen;
    std::vector<core::u64> prev;
  };
  [[nodiscard]] static const proxy::Info* resolve(Mod& mod) noexcept;

  std::vector<Mod> mods_;
};
} // namespace loader
