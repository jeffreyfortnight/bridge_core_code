#pragma once
#include "core/base.h"

#include <string>

namespace proxy::reswrap {
using core::i32;
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 KIND_RESOURCE = 4;
inline constexpr u32 KIND_HEAP = 5;

[[nodiscard]] bool enabled() noexcept;
[[nodiscard]] std::string fr_dump();
void wrap(void* real, u32 kind);
void wrap_out(void** out, u32 kind);
} // namespace proxy::reswrap
