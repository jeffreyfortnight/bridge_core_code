// R2: mirror of the Rust unit tests in verify_ctx.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/verify_ctx.h"

using namespace proxy::verify_ctx;

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(verify_ctx_offsets_match_winnt_amd64) {
  CHECK(CTX_FLAGS == 0x30 && CTX_DR0 == 0x48 && CTX_DR6 == 0x68 && CTX_DR7 == 0x70);
  CHECK(CTX_RDX == 0x88 && CTX_RSI == 0xA8 && CTX_RDI == 0xB0);
  CHECK(CTX_R12 == 0xD8 && CTX_R14 == 0xE8 && CTX_RIP == 0xF8);
}

TEST(verify_ctx_dr0_local_exec_is_bit_zero) {
  CHECK(DR7_L0 == 1);
  CHECK(ABORT_BRANCH_RVA == 0x4FB0E24);
  CHECK(VERIFY_CALLER_RVA == 0x4FB0AEF);
}
#pragma warning(pop)
