// Default diag hook for modules without a page ledger (alloc_shim overrides
// this in handlers/diag_hooks_alloc.cpp).
#include "proxy/diag_hooks.h"

namespace proxy::diaghooks {
void page_ledger_dump_covering(usize, u64) noexcept {}
} // namespace proxy::diaghooks
