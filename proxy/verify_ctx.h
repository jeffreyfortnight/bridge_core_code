#pragma once
#include "core/base.h"

#include <string>

namespace proxy::verify_ctx {
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize CTX_SIZE = 1232;
inline constexpr usize CTX_FLAGS = 0x30;
inline constexpr usize CTX_DR0 = 0x48;
inline constexpr usize CTX_DR6 = 0x68;
inline constexpr usize CTX_DR7 = 0x70;
inline constexpr usize CTX_RDX = 0x88;
inline constexpr usize CTX_RSI = 0xA8;
inline constexpr usize CTX_RDI = 0xB0;
inline constexpr usize CTX_R12 = 0xD8;
inline constexpr usize CTX_R14 = 0xE8;
inline constexpr usize CTX_RIP = 0xF8;
inline constexpr u64 DR7_L0 = 1ull << 0;
inline constexpr usize ABORT_BRANCH_RVA = 0x4FB0E24;
inline constexpr usize VERIFY_CALLER_RVA = 0x4FB0AEF;

[[nodiscard]] bool enabled() noexcept;
[[nodiscard]] std::string stats_line();
void on_fence_verify(usize mirror) noexcept;
bool on_single_step(void* ctx) noexcept;
} // namespace proxy::verify_ctx
