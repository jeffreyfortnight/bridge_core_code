#pragma once
#include "core/base.h"

#include <string>
#include <string_view>

namespace proxy::devwrap {
using core::i32;
using core::u32;
using core::u64;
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

// Per-thread PSO-create ring (RTC_DIAG_PSO_THREAD).
namespace pso_thread {
inline constexpr usize N = 8;
void note(usize slot, i32 hr, u64 out_val) noexcept;
[[nodiscard]] bool enabled() noexcept;
[[nodiscard]] std::string dump_here();
} // namespace pso_thread

// Process-wide GPU event ring (RTC_DIAG_DEV_WATCH).
namespace gpu_ring {
inline constexpr usize N = 16;
[[nodiscard]] bool on() noexcept;
void note_exec(u32 count, usize first_list) noexcept;
void note_signal(u64 value) noexcept;
void note_wait(u64 value) noexcept;
void note_fallback(usize res, u64 gpu_va) noexcept;
void note_subst(usize pso, usize size) noexcept;
[[nodiscard]] std::string dump();
} // namespace gpu_ring

// Dedicated submit ring (same RTC_DIAG_DEV_WATCH gate).
namespace exec_ring {
inline constexpr usize N = 64;
void note(u32 count, usize first_list) noexcept;
[[nodiscard]] std::string dump();
} // namespace exec_ring

[[nodiscard]] bool drain_ctx_enabled() noexcept;
[[nodiscard]] bool fence_trace_enabled() noexcept;
} // namespace proxy::devwrap
