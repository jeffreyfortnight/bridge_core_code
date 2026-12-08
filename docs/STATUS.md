# STATUS — bridge_core_2

Updated: 2026-12-08 (audit A1–A6). This file wins over every other document.
One line per closed wall: docs/HISTORY.md. Knowledge/contracts: SKILL.md. Flag registry: docs/FLAGS.md.
Code history: git log. Session narrative is NOT kept here (AGENTS.md §3).

## Phase
E1k — the image must live past its first tick. Exit criterion: the process living >= 2 s past the
`E1K firsttick` marker on ALL threads. MEASURABLE since A1: firsttick/VEH/UEF lines carry `t_ms`
(GetTickCount64, process-wide), the launcher prints `T0 tick_ms` and `TARGET exit_code`, and
bounded_run reports `survival_ms`/`fatal`/`e1k`. `IDENT` and `PATCH` are confirmed. Per-export
`PFIRST` is NOT the gate.

## Current wall (MEASURED, A4 — two endpoints of one family)
Both are `int3` after a FAILED create, with no proxy frame on the stack; the cause is UNKNOWN.

1. `IMG+0x5707b8c` (P-0061) — `test rax,rax; je int3` after the create `IMG+0x5204e60 ->
   IMG+0x34beb0`. `rsi` is the title's own global `IMG+0x84dcbf0` (empty); the result is stored
   there on success. Only title code/init writes that global, never a device out-param. The
   slot-86 NULL causality is REFUTED (the last slot-86 calls in the preserved wall log are on
   another thread stack). Seen in four runs: a1-sanity (pid 23324), a1-sanity2 (pid 30484),
   a2-sanity (pid 4328), audit-final (pid 11348) — 224 placed each.
2. `IMG+0xabfe1b` (A4) — reached from `IMG+0x193e142 <- IMG+0x34c001 <- IMG+0x14a6351 <-
   IMG+0x14a6252 <- IMG+0x14a61b6 <- IMG+0xf7db62 <- IMG+0xf7c8c1 <- IMG+0xcc1f00 <-
   IMG+0x570009b`, i.e. a SIBLING create wrapper of `IMG+0x34beb0`. Seen in three runs with
   committed evidence: a4-sanity (pid 9168) and a4-sanity3 (pid 14128) — 226 placed each. Not yet
   disassembled.

The endpoint is NOT stable run-to-run: it splits 4:3 over the last seven runs (0x5707b8c with 224
placed, 0xabfe1b with 226 placed) with no executable delta between them
(docs/evidence/a4/ab_log_text.md). Every closed-wall guard stayed 0, so this is a fork in the
title's init path, not a regression. 3 of 7 runs HUNG after the fatal (no process exit within the
60 s cap; the runner kills the tree and reports `exit=killed`).

## Closed walls (see HISTORY.md)
rip=0 (P-0027) / 0x555e3b1 (P-0028), 0x1d52fa1 (P-0032), 0xf2cc4b (P-0034), 0x6eb888 (P-0042),
sentinel 0xffffffff00000001 (P-0045), 0x51fbd71 (P-0051), 0x344196 (P-0054), 0x56b69 (P-0059).

## Reproduction (MEASURED best stack == bounded_run.ps1 defaults)
Run: `tools/scratch/bounded_run.ps1 -Tag <id>` (one launch, preflight >= 12 GiB, 60 s kill, 10 s
cooldown). It writes `mode.txt`, `launcher.out.txt`, `launcher.err.txt` and one `summary.txt` line
with mode/exit/wall/duration/placed/committed/scatter/firsttick/survival_ms/fatal/e1k/skipassert/
sentinel/guards.
Stack (all ON unless noted):
    RTC_FRAMEPACE_X=1 RTC_GFX_DEVICE=real RTC_GFX_VM=precedent RTC_CRED_FACTORY=object
    RTC_DEV_SLOT85_IMPL=1 RTC_SLOT85_HEAP=section RTC_SLOT85_LAYOUT=swizzle RTC_SLOT85_MSAA=committed
    RTC_PHYS_MAP_ALIGN=reservation RTC_DEV_ALLOC2=1 RTC_DESC_HEAP_ABI=1 RTC_SLOT25_ARGS=1
    RTC_DEV_COMMITTED3=1 RTC_DEV_COMPUTE_PSO=1 RTC_DEV_COMPUTE_PSO_SUBSTITUTE=0x9568
    RTC_DEV_CMDSIG_XLAT=1 RTC_DEV_PAGE_POOL=1 RTC_DEV_SAMPLER_UNBOUNDED=1 RTC_DEV_CBV_RAW=1
    RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE=1 RTC_MAP_PLACEHOLDER=late
    RTC_APU=2 RTC_APU_XAPU_PIPELINE=1 RTC_APU_ACP_XAPU_BRIDGE=1 RTC_APU_BRIDGE_FRAMES=960
    RTC_SLOT85_HEAP_CACHE=1 RTC_XG_COMPUTER=full RTC_XMEM_SCATTER_MIXED=1
    RTC_ALLOC_INFO_FORMAT_EXACT=1 RTC_DEV_CMDLIST_LAYOUT=1
    # console-only assert skips (ABI translation, logged on every hit as `VEH skip console assert`):
    RTC_DESC_HEAP_SKIP_ASSERT=1 RTC_SPAN_SKIP_ASSERT=1
    # DIAG-cold (fire only on fault/init, no per-call hot trace):
    RTC_DIAG_CPP_THROW=1 RTC_DIAG_ROOT_SIG=1 RTC_DIAG_FAULT_CTX=1 RTC_DIAG_PAGE_LEDGER=1
    RTC_DIAG_BREAKCTX=1
    # explicitly OFF by the runner (no stale inheritance): RTC_XG_TILING_EXACT, RTC_XMEM_SCATTER_LOCK,
    # RTC_DIAG_SCATTER_RACE, RTC_DIAG_CREATE_LOG, RTC_POOL_COMMIT, RTC_APU_SKIP_ASSERT,
    # RTC_DIAG_HASH_TRACE, RTC_DIAG_XG_TRACE, RTC_SLOT25_TRACE, RTC_DIAG_PSO_CREATE, RTC_VT_AUDIT,
    # RTC_DIAG_APU_ONESHOT
A/B controls: -LegacyXg -NoMixed -NoAllocExact -NoCmdList -NoBridge -Frames N -Audit -Oneshot
-Slot25Trace -DiagPsoCreate.
Logs: %LOCALAPPDATA%/rtc/logs (substitute.log) and %TEMP%/rtc-typed-<pid>.log.
RULE: this stack and bounded_run.ps1 defaults change only together, in one commit.

## Per-run regression guards (bounded_run reports all of them)
0x1d52fa1=0, 0x555e3b1=0, 0xf2cc4b=0, 0x6eb888=0, 0x51fbd71=0, 0x344196=0, 0x56b69=0, sentinel=0,
PAGENUM unaligned=0, placed>=9, committed 30/30, skipassert logged (console-only). `0x5707b8c` is
counted separately: it is the open wall, not a guard.

## Next
1. Disassemble `IMG+0xabfe1b` and its caller `IMG+0x34c001` (`tools/disasm.py`, `tools/pe_rva.py`,
   `tools/table_map.py`) and compare with the `IMG+0x34beb0` chain from P-0061: which create do we
   fail, and why does the title take one branch or the other. Static first, then at most 2 COLD DR
   points, one bounded run at a time. No assert skip. Do NOT implement a PSO container (P-0062)
   without a measured verdict.
2. E1k is measurable now: a run with no fatal after firsttick and `survival_ms >= 2000` is a
   PASS-candidate; confirm 5/5 before tagging. All recent runs are OPEN-fatal (survival ~13-14 s,
   then the create assert).
3. Then E2: present hook, `F` line, p50/p95/p99.

## Risks (top)
- `RTC_SLOT85_HEAP_CACHE` keeps one PC heap per allocation base for the process lifetime; never
  freed while the cache lives. Fine for short runs; revisit for long sessions (heap debt).
  Free commit drifts ~0.2-0.3 GiB per run (30.8 -> 30.0 GiB over four runs).
- 3 of 7 recent runs hung after the fatal instead of exiting (runner kills the tree at 60 s). Cause
  UNKNOWN; the runner records `exit=killed`, so a hang is never mistaken for a pass.
- `RTC_DEV_COMPUTE_PSO_SUBSTITUTE` computes garbage if dispatched; RT-only DIAG-grade; gone before E5.
- P1b core: console PSO cache is RDNA2 microcode (unusable on NVIDIA); shaders.rpf is RPF9-encrypted;
  no DXIL via ReadFile/inflate (the hooks were removed in A2). The clean-room path is a GFX10 ISA
  translator (larp precedent, GPL, multi-session). Do not promise a frame before it.
- Two console-only asserts are skipped (DESC_HEAP/SPAN); each hit is logged and counted.
- `IMG+0x25a087d` (P-0046) and the old intermittent `0xf2cc4b` (1/10 in P-0045) are alternate
  endpoints that can reappear; the guard counts keep them visible.
- W1 (`IMG+0x1712b25`, memset of 2.19 MB to 0x217800) is NOT reached now; open and unmeasured.
- 32x `0xE06D7363` D3D12Core throws per run are non-fatal but unexplained (Phase H).
- Host stability outranks progress: one bounded run, preflight, cooldown, no mass DR (SKILL.md §3).
