// R2: C++ port of proxy/crates/rtc-proxy/src/abi_pages.rs.
#include "proxy/abi_pages.h"

#include <cstdio>

namespace proxy::abi_pages {

bool page_number_ok(usize n) noexcept {
  return n != 0 && n % FRAMES_PER_PAGE == 0 && n <= MAX_PAGE_NUMBER;
}

usize title_roundtrip(usize n) noexcept {
  return ((n >> 4) & ((usize{1} << FRAME_FIELD_BITS) - 1)) << 4;
}

ArrayKind classify_words(const usize* words, usize n) noexcept {
  if (n == 0) return ArrayKind::AllZero;
  usize nz = 0;
  for (usize i = 0; i < n; ++i)
    if (words[i] != 0) ++nz;
  if (nz == 0) return ArrayKind::AllZero;
  if (nz == n) return ArrayKind::Filled;
  return ArrayKind::Mixed;
}

const char* array_kind_name(ArrayKind k) noexcept {
  switch (k) {
    case ArrayKind::Null: return "Null";
    case ArrayKind::AllZero: return "AllZero";
    case ArrayKind::Mixed: return "Mixed";
    case ArrayKind::Filled: return "Filled";
  }
  return "?";
}

void Census::note(usize n) noexcept {
  if (issued_total == 0) {
    min = n;
    max = n;
  } else {
    min = n < min ? n : min;
    max = n > max ? n : max;
  }
  issued_total += 1;
  if (n == 0) zero_issued += 1;
  if (n % FRAMES_PER_PAGE != 0) unaligned += 1;
  if (n > MAX_PAGE_NUMBER) over_ceiling += 1;
}

std::string Census::line() const {
  char buf[256];
  std::snprintf(buf, sizeof(buf),
                "PAGENUM min=0x%llx max=0x%llx unaligned=%llu over_ceiling=%llu zero_issued=%llu "
                "issued_total=%llu",
                static_cast<unsigned long long>(min), static_cast<unsigned long long>(max),
                static_cast<unsigned long long>(unaligned), static_cast<unsigned long long>(over_ceiling),
                static_cast<unsigned long long>(zero_issued), static_cast<unsigned long long>(issued_total));
  return buf;
}
} // namespace proxy::abi_pages
