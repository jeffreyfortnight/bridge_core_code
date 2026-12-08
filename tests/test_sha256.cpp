#include "tests/check.h"

#include "core/sha256.h"

#include <cstring>

namespace {
core::span<const core::u8> bytes(const char* text) {
  return {reinterpret_cast<const core::u8*>(text), std::strlen(text)};
}

bool equals_hex(const std::array<core::u8, 32>& digest, const char* hex) {
  static constexpr char kDigits[] = "0123456789abcdef";
  for (core::usize i = 0; i < digest.size(); ++i) {
    if (hex[2 * i] != kDigits[digest[i] >> 4]) return false;
    if (hex[2 * i + 1] != kDigits[digest[i] & 0xf]) return false;
  }
  return hex[64] == '\0';
}
} // namespace

TEST(sha256_known_vectors) {
  CHECK(equals_hex(core::Sha256::hash(bytes("")),
                   "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
  CHECK(equals_hex(core::Sha256::hash(bytes("abc")),
                   "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
  CHECK(equals_hex(
      core::Sha256::hash(bytes("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")),
      "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"));
}

TEST(sha256_streaming_matches_one_shot) {
  const auto data = bytes("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq");
  core::Sha256 stream;
  for (core::usize i = 0; i < data.size(); ++i) stream.update(data.subspan(i, 1));
  CHECK(stream.finish() == core::Sha256::hash(data));
}
