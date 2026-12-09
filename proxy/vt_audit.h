#pragma once
#include "core/base.h"

namespace proxy::vt_audit {
using core::u32;
using core::u64;
using core::usize;

void enable() noexcept;
[[nodiscard]] bool is_on() noexcept;
[[nodiscard]] bool is_executable(usize p) noexcept;
usize audit(const char* kind, usize this_, const usize* vt, usize max) noexcept;
[[nodiscard]] usize real_len(void* real, usize cap) noexcept;
void register_kind(usize this_, usize real, const char* kind);
[[nodiscard]] const char* kind_by_real(usize real) noexcept;
} // namespace proxy::vt_audit
