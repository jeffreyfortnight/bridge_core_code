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

## Current wall (MEASURED, B4)
`IMG+0x14a6390` — `test rax,rax; je int3` after create-wrapper `IMG+0x5204e60` returns 0
(`docs/evidence/b3/fn_14a6330.txt`). The wall thread's last create-family call is slot `0x85` with
`hr=0x80070057`, `out=0` (`docs/evidence/b4/pso_thread_wall_9948.txt`): same-thread causality CONFIRMED.
The last typed lines show that slot 108 was translated honestly (model size `0x6c0000`), then the PC
refused BOTH the placed and the committed creation of a 3D `R16_TYPELESS` texture (768x768, depth 6,
flags `0x6`) — `docs/evidence/b3/window_31556_14a6390.txt`. The exact invalid desc field is UNKNOWN:
the D3D12 debug layer moves the fatal to `IMG+0x247af2d` early, so it gives no verdict here.

Seen in five clean ON runs: b3-on1 (31556), b4-on2 (30288), b4-ring2 (9948), b4-noswizzle (11648),
b4-on4 (26576). `survival_ms` ~13-14 s, `fatal > 0`, `e1k=OPEN-fatal` in all of them.

The previous two endpoints are **gone in all 5/5 ON runs** (`5707b8c=abfe1b=34c0bd=0`), and the
control with gates OFF still reproduces `IMG+0xabfe1b` (`b3-off-control`, 28924). The gates are NOT
promoted to the production stack. `0x5707b8c` needed two translations: `RESERVED_OK` alone reaches
`OpenExistingHeapFromAddress hr=0x80070057` on a `protect=0x0` region (`window_29660_5707b8c.txt`);
`RESERVE_COMMIT` (one 64 KiB window) removes it. Refuted for the new wall: swizzle setting, dropping
`ALLOW_DEPTH_STENCIL` (early `0xC0000005` regression), dropping `ALLOW_UNORDERED_ACCESS` (no change),
and the debug layer (different fatal). See `docs/evidence/b3/summary.md`, `docs/evidence/b4/summary.md`.

Post-fatal hang: instrumented and now named. `b4-on2` produced `hang-30288.log` (89 threads); the
fatal tid 11640 starts at `IMG+0x2215ea0`, a generic title worker thunk. The cause of not exiting is
still UNKNOWN; the runner cap is 60 s, the launcher waits 55 s so its dump fires first.

## Closed walls (see HISTORY.md)
rip=0 (P-0027) / 0x555e3b1 (P-0028), 0x1d52fa1 (P-0032), 0xf2cc4b (P-0034), 0x6eb888 (P-0042),
sentinel 0xffffffff00000001 (P-0045), 0x51fbd71 (P-0051), 0x344196 (P-0054), 0x56b69 (P-0059).
`0x5707b8c` and `0xabfe1b` (B3/B4): closed only behind default-OFF A/B gates, NOT promoted to the
production stack; both still reproduce with gates OFF.

## Reproduction (MEASURED best stack == bounded_run.ps1 defaults)
Run: `tools/scratch/bounded_run.ps1 -Tag <id>` (one launch, preflight >= 12 GiB, 60 s hard kill,
10 s cooldown; the launcher's own timeout is 55 s so the B0 thread dump fires before the kill). It writes `mode.txt`, `launcher.out.txt`, `launcher.err.txt` and one `summary.txt` line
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
-Slot25Trace -DiagPsoCreate -DiagPsoThread -ReservedOk -ReserveCommit -Alloc2NoPoison -NoSwizzle
-DebugLayer (DIAG-cold, perturbs the run; no fix based on it).
Logs: %LOCALAPPDATA%/rtc/logs (substitute.log) and %TEMP%/rtc-typed-<pid>.log.
RULE: this stack and bounded_run.ps1 defaults change only together, in one commit.

## Per-run regression guards (bounded_run reports all of them)
0x1d52fa1=0, 0x555e3b1=0, 0xf2cc4b=0, 0x6eb888=0, 0x51fbd71=0, 0x344196=0, 0x56b69=0, sentinel=0,
PAGENUM unaligned=0, placed>=9, committed 30/30, skipassert logged (console-only). `0x5707b8c`,
`0xabfe1b`, `0x34c0bd` and `0x14a6390` are counted separately: they are the open wall family, not guards.

## Next
1. Name the exact invalid field of the committed 3D-texture desc (`R16_TYPELESS`, 768x768x6, flags
   `0x6`) with a LOCAL controlled PC device probe, static first. Do not gate another translation
   without that verdict; both flag-drop variants were refuted and deleted (B4 summary).
2. Then repeat the B1/B2 cycle for any new endpoint. A run with no fatal after firsttick and
   `survival_ms >= 2000` is a PASS-candidate; confirm 5/5 before tagging. All current runs are
   OPEN-fatal (survival ~13-14 s).
3. Then E2: present hook, `F` line, p50/p95/p99.

## Risks (top)
- `RTC_SLOT85_RESERVE_COMMIT` commits a 64 KiB window per reserved placement; for a long session the
  windows are never released. Fine for short runs; revisit before E5 (heap debt analogous to the cache).
- `RTC_D3D12_DEBUG=1` moves the fatal to `IMG+0x247af2d` at ~18 s (MEASURED b4-debug); it is a
  perturbation, not a verdict source for the create wall.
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
