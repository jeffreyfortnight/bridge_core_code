// gfx_x diag hook overrides (Rust oracle: cfg(rtc_module = "gfx_x") blocks
// in diag_veh.rs). The remaining gfx_x hooks (pso_thread_dump,
// device_removed_reason, drain_ctx, diag_pso_*, null_ring_dump_last) land
// with the devwrap port; until then they stay no-op defaults here.
#include "proxy/diag_hooks.h"

#include "proxy/devwrap_log.h"
#include "proxy/reswrap.h"
#include "proxy/verify_ctx.h"

namespace proxy::diaghooks {

bool on_single_step_dr0(void* context) noexcept { return verify_ctx::on_single_step(context); }
std::string pso_thread_dump() noexcept { return ""; }
std::optional<u32> device_removed_reason() noexcept { return std::nullopt; }
bool pc_ring_enabled() noexcept { return devwrap::pc_ring_enabled(); }
std::string pc_ring_dump(usize max) { return devwrap::pc_ring_dump(max); }
std::string pc_create_ring_dump() { return devwrap::pc_create_ring_dump(); }
bool drain_ctx_enabled() noexcept { return false; }
void dump_drain_ctx(usize, u32, usize) noexcept {}
bool diag_pso_create() noexcept { return false; }
std::string diag_dump_pso_ring() { return ""; }
void null_ring_dump_last(const char*) {}
bool reswrap_enabled() noexcept { return reswrap::enabled(); }
std::string resfr_dump() { return reswrap::fr_dump(); }
void page_ledger_dump_covering(usize, u64) noexcept {}
} // namespace proxy::diaghooks
