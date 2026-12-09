#pragma once
#include "core/base.h"

#include <array>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace proxy::diagveh {
using core::u16;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

[[nodiscard]] std::string exception_flag_names(u32 f);
[[nodiscard]] const char* exception_class(u32 code) noexcept;
[[nodiscard]] bool is_fatalish(u32 code) noexcept;
[[nodiscard]] std::array<u8, 3> alloc_class(u8 byte) noexcept;

enum class Level { Full, Repeat, Skip };
[[nodiscard]] Level level_for(u32 code, u32 count) noexcept;
[[nodiscard]] Level throw_level(u32 count) noexcept;

struct KeyEntry {
  u32 code = 0;
  u32 hash = 0;
  usize addr = 0;
  u32 count = 0;
};

class KeyTable {
 public:
  static constexpr usize kMaxKeys = 256;
  // Returns the new count, or nullopt when the table is full (dropped++).
  [[nodiscard]] std::optional<u32> hit(u32 code, u32 hash, usize addr);
  [[nodiscard]] std::string summary(usize max) const;
  [[nodiscard]] const std::vector<KeyEntry>& entries() const noexcept { return entries_; }
  [[nodiscard]] u32 dropped() const noexcept { return dropped_; }

 private:
  std::vector<KeyEntry> entries_;
  u32 dropped_ = 0;
};

void install();
[[nodiscard]] std::string describe_addr(usize addr);
[[nodiscard]] std::string module_basename(usize addr);
[[nodiscard]] std::string backtrace_string(u32 skip, u32 n);
// P-0032 one-shot latch on the CURRENT thread: (guard_byte, owner_tid).
[[nodiscard]] std::optional<std::pair<u8, u64>> guard_state() noexcept;
} // namespace proxy::diagveh
