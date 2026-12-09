// alloc_shim diag hooks: Rust oracle calls page_ledger::dump_covering from
// fault_ctx only under cfg(rtc_module = "alloc_shim"). Everything else is
// the shared no-op default set.
#include "proxy/diag_hooks.h"
#include "proxy/page_ledger.h"

namespace proxy::diaghooks {

bool on_single_step_dr0(void*) noexcept { return false; }
std::string pso_thread_dump() noexcept { return ""; }
std::optional<u32> device_removed_reason() noexcept { return std::nullopt; }
bool pc_ring_enabled() noexcept { return false; }
std::string pc_ring_dump(usize) { return ""; }
std::string pc_create_ring_dump() { return ""; }
bool drain_ctx_enabled() noexcept { return false; }
void dump_drain_ctx(usize, u32, usize) noexcept {}
bool diag_pso_create() noexcept { return false; }
std::string diag_dump_pso_ring() { return ""; }
void null_ring_dump_last(const char*) {}
bool reswrap_enabled() noexcept { return false; }
std::string resfr_dump() { return ""; }
void page_ledger_dump_covering(usize target, u64) noexcept { page_ledger::dump_covering(target, 0); }
} // namespace proxy::diaghooks
