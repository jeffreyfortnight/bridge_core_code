#pragma once
#include "core/base.h"

#include <optional>
#include <string>

// Module-specific hooks consumed by diag_veh (Rust oracle: cfg(rtc_module)
// blocks calling devwrap/reswrap/verify_ctx/null_ring/page_ledger).
// Defaults are no-ops; gfx_x and alloc_shim handler ports replace them.
namespace proxy::diaghooks {
using core::u32;
using core::u64;
using core::usize;

// gfx_x verify_ctx: claim a hardware-breakpoint single-step (DR trace).
bool on_single_step_dr0(void* context) noexcept;
// gfx_x devwrap: per-thread PSO ring dump text (PSO THREAD WALL).
std::string pso_thread_dump() noexcept;
// gfx_x devwrap: cached PC device removal reason (cold GetDeviceRemovedReason).
std::optional<u32> device_removed_reason() noexcept;
bool pc_ring_enabled() noexcept;
std::string pc_ring_dump(usize max);
std::string pc_create_ring_dump();
bool drain_ctx_enabled() noexcept;
void dump_drain_ctx(usize image_base, u32 tid, usize rdi) noexcept;
// gfx_x devwrap PSO-create diagnostic (break_ctx at IMG+0x5707b8c).
bool diag_pso_create() noexcept;
std::string diag_dump_pso_ring();
// gfx_x null_ring dump (WRITE_SMALL).
void null_ring_dump_last(const char* tag);
// gfx_x reswrap failure ring (RESFR WALL).
bool reswrap_enabled() noexcept;
std::string resfr_dump();
// alloc_shim page_ledger dump covering an address (fault_ctx).
void page_ledger_dump_covering(usize target, u64 extra) noexcept;
} // namespace proxy::diaghooks
