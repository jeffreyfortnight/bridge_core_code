// R2: C++ port of proxy/crates/rtc-proxy/src/inflate.rs (zlib decompress).
#include "proxy/inflate.h"

#include <array>
#include <vector>

namespace proxy::inflate {
namespace {

constexpr usize kMaxBits = 15;
constexpr std::array<u16, 29> kLengthBase = {3,  4, 5,  6,  7,  8,  9,  10, 11, 13, 15, 17, 19, 23, 27,
                                             31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
constexpr std::array<u8, 29> kLengthExtra = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
                                             3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
constexpr std::array<u16, 30> kDistBase = {1,    2,    3,    4,    5,    7,    9,    13,   17,   25,
                                           33,   49,   65,   97,   129,  193,  257,  385,  513,  769,
                                           1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
constexpr std::array<u8, 30> kDistExtra = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6,
                                           6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
constexpr std::array<usize, 19> kClOrder = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

using detail::Bits;
using detail::Huff;
using detail::Tree;

std::expected<std::pair<Huff, Huff>, Error> fixed_tables() noexcept {
  std::array<u8, 288> lit{};
  for (usize i = 0; i < lit.size(); ++i) lit[i] = i <= 143 ? 8 : (i <= 255 ? 9 : (i <= 279 ? 7 : 8));
  const std::array<u8, 30> dist = {5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                                   5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5};
  auto l = Huff::build(lit.data(), lit.size(), Tree::Fixed);
  auto d = Huff::build(dist.data(), dist.size(), Tree::Fixed);
  if (!l) return std::unexpected(l.error());
  if (!d) return std::unexpected(d.error());
  return std::pair<Huff, Huff>{std::move(*l), std::move(*d)};
}

std::expected<void, Error> inflate_block(const Huff& lit, const Huff& dist, Bits& br, u8* out,
                                         usize out_cap, usize& out_len) noexcept {
  while (true) {
    const auto symr = lit.decode(br);
    if (!symr) return std::unexpected(symr.error());
    const u16 sym = *symr;
    if (sym <= 255) {
      if (out_len >= out_cap) return std::unexpected(Error::OutputOverflow);
      out[out_len++] = static_cast<u8>(sym);
    } else if (sym == 256) {
      return {};
    } else if (sym >= 257 && sym <= 285) {
      const usize i = sym - 257;
      const auto lenr = br.get(kLengthExtra[i]);
      if (!lenr) return std::unexpected(lenr.error());
      const usize len = kLengthBase[i] + *lenr;
      const auto ds = dist.decode(br);
      if (!ds) return std::unexpected(ds.error());
      const usize dsym = *ds;
      if (dsym >= kDistBase.size()) return std::unexpected(Error::BadDistance);
      const auto dr = br.get(kDistExtra[dsym]);
      if (!dr) return std::unexpected(dr.error());
      const usize d = kDistBase[dsym] + *dr;
      if (d > out_len || out_len + len > out_cap) return std::unexpected(Error::BadDistance);
      for (usize k = 0; k < len; ++k) out[out_len] = out[out_len - d], ++out_len;
    } else {
      return std::unexpected(Error::BadHuffman);
    }
  }
}

} // namespace

namespace detail {

std::expected<u32, Error> Bits::get(u32 n) noexcept {
  while (nbits < n) {
    if (pos >= len) return std::unexpected(Error::Truncated);
    bit |= static_cast<u32>(data[pos++]) << nbits;
    nbits += 8;
  }
  const u32 mask = n == 32 ? 0xFFFFFFFFu : ((1u << n) - 1u);
  const u32 v = bit & mask;
  bit >>= n;
  nbits -= n;
  return v;
}

void Bits::align() noexcept {
  bit = 0;
  nbits = 0;
}

std::expected<Huff, Error> Huff::build(const u8* lengths, usize n, Tree tree) noexcept {
  Huff h;
  for (usize i = 0; i < n; ++i) {
    if (lengths[i] > kMaxBits) return std::unexpected(Error::BadHuffman);
    h.counts[lengths[i]]++;
  }
  h.counts[0] = 0;
  usize max = 0;
  for (usize i = kMaxBits; i >= 1; --i) {
    if (h.counts[i] != 0) {
      max = i;
      break;
    }
  }
  if (max != 0) {
    i32 left = 1;
    for (usize len = 1; len <= kMaxBits; ++len) {
      left = (left << 1) - static_cast<i32>(h.counts[len]);
      if (left < 0) return std::unexpected(Error::BadHuffman);
    }
    if (left > 0) {
      const bool allowed = tree == Tree::Fixed || (tree == Tree::Data && max == 1);
      if (!allowed) return std::unexpected(Error::BadHuffman);
    }
  }
  std::array<u16, kMaxBits + 1> offs{};
  for (usize i = 1; i <= kMaxBits; ++i) offs[i] = static_cast<u16>(offs[i - 1] + h.counts[i - 1]);
  h.symbols.assign(n, 0);
  for (usize sym = 0; sym < n; ++sym) {
    if (lengths[sym] != 0) {
      h.symbols[offs[lengths[sym]]] = static_cast<u16>(sym);
      offs[lengths[sym]]++;
    }
  }
  return h;
}

std::expected<u16, Error> Huff::decode(Bits& br) const noexcept {
  i32 code = 0;
  i32 first = 0;
  i32 index = 0;
  for (usize len = 1; len <= kMaxBits; ++len) {
    const auto b = br.get(1);
    if (!b) return std::unexpected(b.error());
    code |= static_cast<i32>(*b);
    const i32 count = counts[len];
    if (code - first < count) {
      const usize i = static_cast<usize>(index + (code - first));
      if (i >= symbols.size()) return std::unexpected(Error::BadHuffman);
      return symbols[i];
    }
    index += count;
    first = (first + count) << 1;
    code <<= 1;
  }
  return std::unexpected(Error::BadHuffman);
}

} // namespace detail

u32 adler32(const u8* data, usize len) noexcept {
  constexpr u32 kMod = 65521;
  constexpr usize kNmax = 5552;
  u32 a = 1;
  u32 b = 0;
  for (usize off = 0; off < len; off += kNmax) {
    const usize chunk = len - off < kNmax ? len - off : kNmax;
    for (usize i = 0; i < chunk; ++i) {
      a += data[off + i];
      b += a;
    }
    a %= kMod;
    b %= kMod;
  }
  return (b << 16) | a;
}

std::expected<usize, Error> zlib_decompress(const u8* src, usize src_len, u8* out, usize out_cap) noexcept {
  if (src_len < 6) return std::unexpected(Error::Header);
  const u8 cmf = src[0];
  const u8 flg = src[1];
  if ((cmf & 0x0F) != 8 || ((static_cast<u16>(cmf) << 8 | flg) % 31) != 0 || (flg & 0x20) != 0)
    return std::unexpected(Error::Header);
  Bits br{src + 2, src_len - 2};
  usize out_len = 0;
  while (true) {
    const auto last = br.get(1);
    if (!last) return std::unexpected(last.error());
    const auto btype = br.get(2);
    if (!btype) return std::unexpected(btype.error());
    switch (*btype) {
      case 0: {
        br.align();
        const auto lenr = br.get(16);
        if (!lenr) return std::unexpected(lenr.error());
        const auto nlenr = br.get(16);
        if (!nlenr) return std::unexpected(nlenr.error());
        const usize len = *lenr;
        if (len != ((~static_cast<usize>(*nlenr)) & 0xFFFFu)) return std::unexpected(Error::BadLength);
        for (usize i = 0; i < len; ++i) {
          const auto b = br.get(8);
          if (!b) return std::unexpected(b.error());
          if (out_len >= out_cap) return std::unexpected(Error::OutputOverflow);
          out[out_len++] = static_cast<u8>(*b);
        }
        break;
      }
      case 1: {
        auto tables = fixed_tables();
        if (!tables) return std::unexpected(tables.error());
        if (auto r = inflate_block(tables->first, tables->second, br, out, out_cap, out_len); !r)
          return std::unexpected(r.error());
        break;
      }
      case 2: {
        const auto hlit_r = br.get(5);
        const auto hdist_r = br.get(5);
        const auto hclen_r = br.get(4);
        if (!hlit_r) return std::unexpected(hlit_r.error());
        if (!hdist_r) return std::unexpected(hdist_r.error());
        if (!hclen_r) return std::unexpected(hclen_r.error());
        const usize hlit = *hlit_r + 257;
        const usize hdist = *hdist_r + 1;
        const usize hclen = *hclen_r + 4;
        if (hlit > 286 || hdist > 30) return std::unexpected(Error::BadHuffman);
        std::array<u8, 19> cl{};
        for (usize i = 0; i < hclen; ++i) {
          const auto v = br.get(3);
          if (!v) return std::unexpected(v.error());
          cl[kClOrder[i]] = static_cast<u8>(*v);
        }
        auto clh = Huff::build(cl.data(), cl.size(), Tree::CodeLengths);
        if (!clh) return std::unexpected(clh.error());
        std::vector<u8> lengths(hlit + hdist, 0);
        usize i = 0;
        while (i < lengths.size()) {
          const auto symr = clh->decode(br);
          if (!symr) return std::unexpected(symr.error());
          const u16 sym = *symr;
          if (sym <= 15) {
            lengths[i++] = static_cast<u8>(sym);
          } else if (sym == 16) {
            if (i == 0) return std::unexpected(Error::BadHuffman);
            const auto rep_r = br.get(2);
            if (!rep_r) return std::unexpected(rep_r.error());
            const usize rep = 3 + *rep_r;
            if (i + rep > lengths.size()) return std::unexpected(Error::BadHuffman);
            const u8 prev = lengths[i - 1];
            for (usize k = 0; k < rep; ++k) lengths[i++] = prev;
          } else if (sym == 17) {
            const auto rep_r = br.get(3);
            if (!rep_r) return std::unexpected(rep_r.error());
            const usize rep = 3 + *rep_r;
            if (i + rep > lengths.size()) return std::unexpected(Error::BadHuffman);
            i += rep;
          } else if (sym == 18) {
            const auto rep_r = br.get(7);
            if (!rep_r) return std::unexpected(rep_r.error());
            const usize rep = 11 + *rep_r;
            if (i + rep > lengths.size()) return std::unexpected(Error::BadHuffman);
            i += rep;
          } else {
            return std::unexpected(Error::BadHuffman);
          }
        }
        auto lit = Huff::build(lengths.data(), hlit, Tree::Data);
        if (!lit) return std::unexpected(lit.error());
        auto dist = Huff::build(lengths.data() + hlit, hdist, Tree::Data);
        if (!dist) return std::unexpected(dist.error());
        if (auto r = inflate_block(*lit, *dist, br, out, out_cap, out_len); !r)
          return std::unexpected(r.error());
        break;
      }
      default:
        return std::unexpected(Error::BadBlockType);
    }
    if (*last == 1) break;
  }
  if (src_len < 4) return std::unexpected(Error::Truncated);
  const u32 want = (static_cast<u32>(src[src_len - 4]) << 24) | (static_cast<u32>(src[src_len - 3]) << 16) |
                   (static_cast<u32>(src[src_len - 2]) << 8) | src[src_len - 1];
  if (adler32(out, out_len) != want) return std::unexpected(Error::Adler);
  return out_len;
}
} // namespace proxy::inflate
