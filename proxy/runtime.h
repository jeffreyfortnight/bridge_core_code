#pragma once
#include "core/base.h"
#include "proxy/abi.h"

#include <array>
#include <optional>
#include <string>

#ifndef BRIDGE_PROXY_MODULE
#define BRIDGE_PROXY_MODULE "?"
#endif

namespace proxy::runtime {
using core::u8;
using core::u16;
using core::u32;
using core::u64;
using core::usize;

// Defined by the per-module generated.cpp (mirrors Rust `generated::SLOTS` + `INFO`).
extern const Info* info() noexcept;
inline const Slot& slot_at(usize idx) noexcept { return info()->slots[idx]; }
// Slot atomics are the interior-mutable state (Rust accesses them through
// &Slot the same way); storage itself is non-const.
inline Slot& slot_mut_at(usize idx) noexcept {
  return const_cast<Slot&>(info()->slots[idx]);
}
inline usize slot_count() noexcept { return info()->n; }

// Dispatch entry used by generated stub wrappers and typed fallbacks.
u64 dispatch(usize idx, std::array<u64, 4> args);
void note(usize idx, std::array<u64, 4> args, u64 ret);
[[nodiscard]] u64 typed_ret(usize idx, std::array<u64, 4> args);

// Pure helpers (unit-tested against the Rust oracle behavior).
[[nodiscard]] std::optional<std::string> trace_dir(std::optional<std::string> override_dir,
                                                   std::optional<std::string> local_appdata);
[[nodiscard]] std::string trace_path(const std::string& dir, const std::string& module);
[[nodiscard]] bool forward_flag_accepts(std::optional<std::string_view> v) noexcept;
[[nodiscard]] bool forward_enabled_for(std::string_view symbol) noexcept;
[[nodiscard]] char sanitize_byte(unsigned char c) noexcept;
[[nodiscard]] std::optional<std::pair<u32, u64>> parse_ret_value(std::string_view s);

// System32 export resolution (LoadLibraryExW + GetProcAddress), 0 = not found.
[[nodiscard]] usize resolve_system32_export(std::string_view dll, std::string_view export_name) noexcept;
} // namespace proxy::runtime
