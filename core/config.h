#pragma once
#include "core/base.h"
#include "core/flat_map.h"

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace core {
// R1: minimal TOML subset for the C++ launcher. Sections are [name], keys are
// key=value, '#' starts a comment, and values may be double-quoted.
class Config {
 public:
  [[nodiscard]] static std::optional<Config> load(const wchar_t* path) noexcept;

  [[nodiscard]] std::optional<std::string> get(std::string_view section,
                                               std::string_view key) const noexcept;
  [[nodiscard]] std::optional<u64> get_u64(std::string_view section,
                                           std::string_view key) const noexcept;
  [[nodiscard]] bool get_bool(std::string_view section, std::string_view key,
                              bool fallback) const noexcept;
  // R1 proxy preflight needs every value of `[proxy]` (the DLL overrides).
  [[nodiscard]] std::vector<std::pair<std::string, std::string>> section(
      std::string_view name) const noexcept;

 private:
  FlatMap<std::string, FlatMap<std::string, std::string>> sections_;
};
} // namespace core
