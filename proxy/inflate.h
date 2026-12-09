#pragma once
#include "core/base.h"

#include <array>
#include <expected>
#include <vector>

namespace proxy::inflate {
using core::i32;
using core::u8;
using core::u16;
using core::u32;
using core::usize;

enum class Error { Header, Truncated, BadBlockType, BadHuffman, BadLength, BadDistance, OutputOverflow, Adler };

[[nodiscard]] std::expected<usize, Error> zlib_decompress(const u8* src, usize src_len, u8* out,
                                                          usize out_cap) noexcept;
[[nodiscard]] u32 adler32(const u8* data, usize len) noexcept;

// Huffman table type, exposed for unit tests (the Rust tests exercise
// Huff::build directly); production code goes through zlib_decompress.
namespace detail {
inline constexpr usize kMaxBits = 15;
enum class Tree { CodeLengths, Data, Fixed };
struct Bits {
  const u8* data;
  usize len;
  usize pos = 0;
  u32 bit = 0;
  u32 nbits = 0;
  [[nodiscard]] std::expected<u32, Error> get(u32 n) noexcept;
  void align() noexcept;
};
struct Huff {
  std::array<u16, kMaxBits + 1> counts{};
  std::vector<u16> symbols;
  [[nodiscard]] static std::expected<Huff, Error> build(const u8* lengths, usize n, Tree tree) noexcept;
  [[nodiscard]] std::expected<u16, Error> decode(Bits& br) const noexcept;
};
} // namespace detail
} // namespace proxy::inflate
