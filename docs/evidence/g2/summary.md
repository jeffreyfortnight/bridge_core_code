# G2 — cold DR0 capture at branch A (MEASURED)

Instrumentation: `RTC_DIAG_VERIFY_CTX=1` (DIAG-cold, default OFF, `-DiagVerifyCtx`), one exec
DR0 at `IMG+0x4fb0e24`, armed only when `fence_get_gpu_address` returns to `IMG+0x4fb0aef`.
Disabled DR0 in the VEH on the first hit. Static target/offsets: `static_contract.md` and the
`static_*.txt` disassemblies. `verify_build2.log` = `verify.ps1` ALL PASS; `flag_lint: OK`.

## Runs (D0: serial, one launch, preflight, 30 s cooldown; guard counts 0)

- `g2-verifyctx-1`: wall `IMG+0x2474606` reproduced (10 hits); the first build logged
  `VERIFYCTX arm failed (no DR touched)` and did not capture. That build lacked a failure reason.
- `g2-verifyctx-2`: wall `IMG+0x2474606`/`0x2474606=12`, `survival_ms=22281`, `e1k=OPEN-fatal`,
  all regression guards 0. The DR armed once and fired once:

```text
VERIFYCTX armed target=IMG+0x4fb0e24 mirror=0x264e43c5b80 tid=4352
VERIFYCTX branchA t_ms=12524625 tid=4352 dr6=0xffff0ff1 rip=IMG+0x4fb0e24
  rdx=0xffffffffffffffff rdi=0x264e43c5b80 [rdi]=0xffffffffffffffff
  mirror=0x264e43c5b80 mirror_match=true rsi=0x2c6 r12=0x7ff70440a330 r14=0x0
```

Exact log lines: `verifyctx_excerpt.txt`. `dr6` had unrelated/reserved bits set; the claim was
gated on DR6 bit 0 **and** RIP == `IMG+0x4fb0e24`, and both local DR0 and DR6 were cleared in that
same VEH context.

## Verdict

**V-RACE CONFIRMED (MEASURED).** At the comparison branch, before the abort reporter could touch
registers, `rdx == -1`, `rdi` is exactly our fence mirror, and `[rdi] == -1`. F3's valid
`0x356` was read milliseconds later at the int3; the mirror is racing. The source of the
`-1` remains the F2-measured path: PC `GetCompletedValue` returns `u64::MAX` on the title's
stale/invalid shared fence and `mirror_poller` stores it (F3's partial suppression did not cover
all paths/did not remove the wall). F3's "mirror is not compared" conclusion is refuted;
F3's "suppression did not close the wall" remains valid.

Not measured here: WHY that PC fence object is stale (creation vs reuse vs slot). G2 does not
promote a fix; G3 must be gated by this verdict and A/B 5/5 with OFF reproducing.
