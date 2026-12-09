#pragma once
#include "core/base.h"

#include <cstring>

namespace proxy {
using core::u16;
using core::u32;
using core::u8;

struct Guid {
  u32 d1;
  u16 d2;
  u16 d3;
  u8 d4[8];
  bool operator==(const Guid& o) const noexcept {
    return d1 == o.d1 && d2 == o.d2 && d3 == o.d3 && std::memcmp(d4, o.d4, 8) == 0;
  }
};
static_assert(sizeof(Guid) == 16);
} // namespace proxy
