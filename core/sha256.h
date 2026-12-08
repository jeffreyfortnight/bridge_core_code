#pragma once
#include "core/base.h"

#include <array>

namespace core {
// FIPS 180-4 SHA-256, std-only. Same digest as rtc-launcher/src/sha256.rs (S6):
// the launcher REFUSES the image when expect_sha256 does not match.
class Sha256 {
 public:
  void update(span<const u8> data) noexcept;
  [[nodiscard]] std::array<u8, 32> finish() noexcept;
  [[nodiscard]] static std::array<u8, 32> hash(span<const u8> data) noexcept;

 private:
  void block(const u8* p) noexcept;

  std::array<u32, 8> h_{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
  std::array<u8, 64> buf_{};
  usize bufn_ = 0;
  u64 len_ = 0;
};
} // namespace core
