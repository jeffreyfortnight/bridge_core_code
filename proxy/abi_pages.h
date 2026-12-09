#pragma once
#include "core/base.h"

#include <string>
#include <vector>

namespace proxy::abi_pages {
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize PAGE_BYTES = 64 * 1024;
inline constexpr usize FRAME_BYTES = 4 * 1024;
inline constexpr usize FRAMES_PER_PAGE = PAGE_BYTES / FRAME_BYTES;
inline constexpr u32 FRAME_FIELD_BITS = 21;
inline constexpr usize MAX_PAGE_NUMBER = ((usize{1} << FRAME_FIELD_BITS) - 1) * FRAMES_PER_PAGE;

[[nodiscard]] bool page_number_ok(usize n) noexcept;
[[nodiscard]] usize title_roundtrip(usize n) noexcept;

enum class ArrayKind { Null, AllZero, Mixed, Filled };
[[nodiscard]] ArrayKind classify_words(const usize* words, usize n) noexcept;
[[nodiscard]] const char* array_kind_name(ArrayKind k) noexcept;

struct Census {
  u64 issued_total = 0;
  usize min = 0;
  usize max = 0;
  u64 unaligned = 0;
  u64 over_ceiling = 0;
  u64 zero_issued = 0;
  void note(usize n) noexcept;
  [[nodiscard]] std::string line() const;
};
} // namespace proxy::abi_pages
