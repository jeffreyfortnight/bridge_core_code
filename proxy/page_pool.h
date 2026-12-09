#pragma once
#include "core/base.h"

#include <expected>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

namespace proxy::page_pool {
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize PAGE = 0x10000;
inline constexpr usize FRAMES = PAGE >> 12;

struct Allocated {
  usize first_page = 0;
  usize pages = 0;
  usize bytes = 0;
};

// Reserves page numbers into `out` (section creation is deferred to bind).
[[nodiscard]] std::expected<Allocated, u32> allocate(usize pages, usize* out);
[[nodiscard]] std::optional<std::pair<usize, usize>> lookup(usize number);
[[nodiscard]] std::optional<std::pair<usize, usize>> bind(usize number, std::optional<usize> desired);
[[nodiscard]] std::optional<usize> choose_index(usize pages, const u8* used, usize used_len, usize home,
                                                std::optional<usize> desired) noexcept;
[[nodiscard]] std::tuple<usize, usize, usize> stats();
} // namespace proxy::page_pool
