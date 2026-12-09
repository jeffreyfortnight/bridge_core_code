#pragma once
#include "core/base.h"

#include <string>
#include <string_view>

namespace proxy::devwrap {
using core::u32;
using core::usize;

using LoggerFn = void (*)(const char*);
void set_logger(LoggerFn f) noexcept;
void log(std::string_view msg);
void diag_line(std::string_view msg);
// Single-region VirtualQuery predicates (Rust devwrap::readable/writable).
[[nodiscard]] bool readable(usize addr, usize len) noexcept;
[[nodiscard]] bool writable(usize addr, usize len) noexcept;

// J1 pc_ring (atomics-only ring of the last PC calls; RTC_DIAG_PC_RING).
[[nodiscard]] bool pc_ring_enabled() noexcept;
[[nodiscard]] u32 pc_ring_obj_slot(u32 kind, u32 slot) noexcept;
void pc_ring_note(u32 slot, usize a0, usize a1, usize a2, usize a3) noexcept;
[[nodiscard]] std::string pc_ring_dump(usize n);
[[nodiscard]] std::string pc_create_ring_dump();
} // namespace proxy::devwrap
