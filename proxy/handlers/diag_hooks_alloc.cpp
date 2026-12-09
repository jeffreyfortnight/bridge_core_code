// alloc_shim diag hook override (Rust oracle: cfg(rtc_module = "alloc_shim")
// page_ledger dump in fault_ctx).
#include "proxy/diag_hooks.h"
#include "proxy/page_ledger.h"

namespace proxy::diaghooks {
void page_ledger_dump_covering(usize target, u64) noexcept { page_ledger::dump_covering(target, 0); }
} // namespace proxy::diaghooks
