#include "core/config.h"

#include <fstream>
#include <string>

namespace core {
namespace {
std::string trim(std::string s) noexcept {
  const auto first = s.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return {};
  const auto last = s.find_last_not_of(" \t\r\n");
  return s.substr(first, last - first + 1);
}

std::string unquote(std::string v) noexcept {
  v = trim(std::move(v));
  if (v.size() >= 2 && v.front() == '"' && v.back() == '"') return v.substr(1, v.size() - 2);
  return v;
}
} // namespace

std::optional<Config> Config::load(const wchar_t* path) noexcept {
  if (path == nullptr) return std::nullopt;
  std::ifstream file(path);
  if (!file) return std::nullopt;

  Config config;
  std::string line;
  std::string section;
  while (std::getline(file, line)) {
    const auto hash = line.find('#');
    if (hash != std::string::npos) line.erase(hash);
    line = trim(std::move(line));
    if (line.empty()) continue;
    if (line.front() == '[' && line.back() == ']') {
      section = line.substr(1, line.size() - 2);
      continue;
    }
    const auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    const auto key = trim(line.substr(0, eq));
    if (key.empty()) continue;
    config.sections_.find_or_insert(section).insert_or_assign(key, unquote(line.substr(eq + 1)));
  }
  return config;
}

std::optional<std::string> Config::get(std::string_view section, std::string_view key) const noexcept {
  const auto* sec = sections_.find(std::string(section));
  if (sec == nullptr) return std::nullopt;
  const auto* value = sec->find(std::string(key));
  if (value == nullptr) return std::nullopt;
  return std::optional<std::string>(*value);
}

std::optional<u64> Config::get_u64(std::string_view section, std::string_view key) const noexcept {
  const auto value = get(section, key);
  if (!value) return std::nullopt;
  try {
    usize used = 0;
    const u64 parsed = std::stoull(*value, &used, 0);
    return used == value->size() ? std::optional<u64>(parsed) : std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

bool Config::get_bool(std::string_view section, std::string_view key, bool fallback) const noexcept {
  const auto value = get(section, key);
  if (!value) return fallback;
  return *value == "1" || *value == "true";
}

std::vector<std::pair<std::string, std::string>> Config::section(std::string_view name) const noexcept {
  std::vector<std::pair<std::string, std::string>> out;
  const auto* sec = sections_.find(std::string(name));
  if (sec == nullptr) return out;
  out.reserve(sec->size());
  for (const auto& entry : *sec) out.emplace_back(entry.first, entry.second);
  return out;
}
} // namespace core
