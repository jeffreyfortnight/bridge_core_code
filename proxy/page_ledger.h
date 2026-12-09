#pragma once
#include "core/base.h"

namespace proxy::page_ledger {
using core::i32;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr u8 SITE_ALLOC = 1;
inline constexpr u8 SITE_MAP = 2;
inline constexpr u8 SITE_SCATTER = 3;
inline constexpr u8 SITE_FREE = 4;
inline constexpr u8 SITE_READBACK = 5;

[[nodiscard]] const char* site_name(u8 site) noexcept;
[[nodiscard]] u64 checksum(const usize* words, usize n) noexcept;
[[nodiscard]] u64 tick() noexcept;
[[nodiscard]] bool enabled() noexcept;
void record(u8 site, u8 kind, usize array, usize n, const usize* words, usize words_len, i32 ret,
            u32 gle) noexcept;
void dump(const char* reason);
void dump_covering(usize addr, usize value);
} // namespace proxy::page_ledger
