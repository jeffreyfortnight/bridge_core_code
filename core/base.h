#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace core {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using usize = std::size_t;
using isize = std::ptrdiff_t;
using std::span;

inline constexpr u64 align_up(u64 v, u64 a) noexcept { return (v + a - 1) & ~(a - 1); }
} // namespace core
