// R2: mirror of the Rust unit tests in inflate.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/inflate.h"

#include <string>
#include <vector>

using namespace proxy::inflate;

namespace {
std::vector<u8> unhex(const char* hex) {
  std::vector<u8> out;
  for (std::size_t i = 0; hex[i] != '\0' && hex[i + 1] != '\0'; i += 2) {
    auto val = [](char c) -> u32 {
      if (c >= '0' && c <= '9') return static_cast<u32>(c - '0');
      if (c >= 'a' && c <= 'f') return static_cast<u32>(c - 'a' + 10);
      return static_cast<u32>(c - 'A' + 10);
    };
    out.push_back(static_cast<u8>((val(hex[i]) << 4) | val(hex[i + 1])));
  }
  return out;
}

void run(const char* hex, const std::vector<u8>& expect) {
  const std::vector<u8> src = unhex(hex);
  std::vector<u8> out(expect.empty() ? 1 : expect.size());
  const auto r = zlib_decompress(src.data(), src.size(), out.data(), out.size());
  CHECK(r.has_value());
  if (r) {
    CHECK(*r == expect.size());
    CHECK(std::vector<u8>(out.begin(), out.begin() + static_cast<long>(*r)) == expect);
  }
}
} // namespace

TEST(inflate_stored_block) {
  run("7801013c00c3ff73746f72656420626c6f636b207061796c6f616473746f72656420626c6f636b207061796c6f616473746f72656420626c6f636b207061796c6f6164c9401753",
      {'s','t','o','r','e','d',' ','b','l','o','c','k',' ','p','a','y','l','o','a','d',
       's','t','o','r','e','d',' ','b','l','o','c','k',' ','p','a','y','l','o','a','d',
       's','t','o','r','e','d',' ','b','l','o','c','k',' ','p','a','y','l','o','a','d'});
}

TEST(inflate_fixed_block) {
  run("78dacb48cdc9c95728cf2fca49d151c8c0c10100038c0dad",
      {'h','e','l','l','o',' ','w','o','r','l','d',',',' ','h','e','l','l','o',' ','w','o','r','l','d',',',' ',
       'h','e','l','l','o',' ','w','o','r','l','d'});
}

TEST(inflate_dynamic_block) {
  std::vector<u8> expect;
  const std::string phrase = "The quick brown fox jumps over the lazy dog. ";
  for (int i = 0; i < 40; ++i) expect.insert(expect.end(), phrase.begin(), phrase.end());
  run("78da0bc94855282ccd4cce56482aca2fcf5348cbaf50c82acd2d2856c82f4b2d5228014ae72456552aa4e4a7eb29848c2a1e553caa7854f1a8e251c5c34b3100880a8637", expect);
}

TEST(inflate_binary_dynamic_block) {
  std::vector<u8> expect;
  for (int rep = 0; rep < 8; ++rep)
    for (int b = 0; b < 256; ++b) expect.push_back(static_cast<u8>(b));
  run("78da6360646266616563e7e0e4e2e6e1e5e3171014121611151397909492969195935750545256515553d7d0d4d2d6d1d5d33730343236313533b7b0b4b2b6b1b5b37770747276717573f7f0f4f2f6f1f5f30f080c0a0e090d0b8f888c8a8e898d8b4f484c4a4e494d4bcfc8cccacec9cdcb2f282c2a2e292d2bafa8acaaaea9adab6f686c6a6e696d6befe8eceaeee9edeb9f3071d2e42953a74d9f3173d6ec3973e7cd5fb070d1e2254b972d5fb172d5ea356bd7addfb071d3e62d5bb76ddfb173d7ee3d7bf7ed3f70f0d0e123478f1d3f71f2d4e93367cf9dbf70f1d2e52b57af5dbf71f3d6ed3b77efdd7ff0f0d1e3274f9f3d7ff1f2d5eb376fdfbdfff0f1d3e72f5fbf7dfff1f3d7ef3f7ffffd6718f5ffa8ff47fd3feaff51ff8ffa7f04fa1f004138fc2e", expect);
}

TEST(inflate_corrupt_checksum_is_an_error) {
  std::vector<u8> bad = unhex("78dacb48cdc9c95728cf2fca49d151c8c0c10100038c0dad");
  bad.back() ^= 0xFF;
  std::array<u8, 64> out{};
  const auto r = zlib_decompress(bad.data(), bad.size(), out.data(), out.size());
  CHECK(!r && r.error() == Error::Adler);
}

TEST(inflate_truncated_stream_is_an_error) {
  std::vector<u8> src = unhex("78da0bc94855282ccd4cce56482aca2fcf5348cbaf50c82acd2d2856c82f4b2d5228014ae72456552aa4e4a7eb29848c2a1e553caa7854f1a8e251c5c34b3100880a8637");
  src.resize(src.size() / 2);
  std::array<u8, 4096> out{};
  const auto r = zlib_decompress(src.data(), src.size(), out.data(), out.size());
  CHECK(!r && (r.error() == Error::Truncated || r.error() == Error::Adler ||
               r.error() == Error::BadHuffman));
}

TEST(inflate_single_symbol_eob_ok) {
  const std::vector<u8> src = unhex("780105c081000000000090ff6b0000000001");
  std::array<u8, 16> out{};
  const auto r = zlib_decompress(src.data(), src.size(), out.data(), out.size());
  CHECK(r && *r == 0);
}

TEST(inflate_single_symbol_unused_bit_rejected) {
  const std::vector<u8> src = unhex("780105c081000000000090ff6b0200000001");
  std::array<u8, 16> out{};
  const auto r = zlib_decompress(src.data(), src.size(), out.data(), out.size());
  CHECK(!r && r.error() == Error::BadHuffman);
}

TEST(inflate_literal_with_empty_distance_tree) {
  const std::vector<u8> src = unhex("780105c0010500000000a06dfd3f150100420042");
  std::array<u8, 16> out{};
  const auto r = zlib_decompress(src.data(), src.size(), out.data(), out.size());
  CHECK(r && *r == 1);
  CHECK(out[0] == 'A');
}

TEST(inflate_huff_build_rules) {
  using detail::Huff;
  using detail::Tree;
  const u8 over[] = {1, 1, 1};
  CHECK(!Huff::build(over, 3, Tree::Data));
  CHECK(!Huff::build(over, 3, Tree::CodeLengths));
  const u8 two[] = {2};
  CHECK(!Huff::build(two, 1, Tree::Data));
  const u8 one[] = {1};
  CHECK(Huff::build(one, 1, Tree::Data).has_value());
  const u8 zeros[] = {0, 0, 0};
  CHECK(Huff::build(zeros, 3, Tree::Data).has_value());
  const u8 incomplete_cl[] = {2, 2, 2};
  CHECK(!Huff::build(incomplete_cl, 3, Tree::CodeLengths));
}

TEST(inflate_adler32_matches_zlib_on_long_input) {
  std::vector<u8> data(100000);
  for (std::size_t i = 0; i < data.size(); ++i) data[i] = static_cast<u8>(i % 256);
  CHECK(adler32(data.data(), data.size()) == 0x61657a0fu);
  CHECK(adler32(data.data(), 0) == 1);
}
