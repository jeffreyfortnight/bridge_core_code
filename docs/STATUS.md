# STATUS — bridge_core_2

Updated: 2026-12-10 (S-series cleanup + E1k assault; baseline re-measured).
This file wins over every other document. Closed walls: `docs/HISTORY.md`. Contracts and traps:
`SKILL.md`. Flag registry: `docs/FLAGS.md`. Code history: `git log` (session narrative is NOT kept
here, AGENTS §3).

## Phase
E1k — the image must live past its first tick. Exit criterion: the process living >= 2 s past the
`E1K firsttick` marker on ALL threads, `fatal=0`, all guards 0, 5/5 clean production runs. Runner
`fatal` counts UNHANDLED events only (UEF + distinct AV/int3 events not VEH-skipped; skipped console
asserts and guard-skipped memset-null calls are handled, not fatal). MEASURABLE since A1:
firsttick/VEH/UEF lines carry `t_ms` (GetTickCount64), the launcher prints `T0 tick_ms` and
`TARGET exit_code`, and bounded_run reports `survival_ms`/`fatal`/`e1k`. `IDENT` and `PATCH` are
confirmed. Per-export `PFIRST` is NOT the gate. Progress: ROADMAP (P1 = E1k).

## Current wall (MEASURED, S0 baseline 2026-12-10)
`s0-baseline` (production stack, free 37.8 GiB): wall `IMG+0x2474606`, `firsttick=1`,
`survival_ms=43156`, `fatal=8`, guards `2474606=13`, `131a2ad=28`, every other guard 0,
`skipassert=16`; the process hung after the fatal and was killed at 60 s. This is the parity
reference for every mechanical step.
The wall itself: PC device loss `0x887A0001` (DXGI_ERROR_INVALID_CALL) latches ~610-625 ms after the
last device call and the last scatter map of the loading burst, in a window with ZERO calls on every
instrumented channel (complete PcRing incl. all overrides, REALDEV vtable hook on the real
device/queues, phys scatter ring; title threads all waiting per FLIPTHR). ETW (owner-elevated,
`docs/evidence/j9h-etw1/`): 612 ms of provider silence ending at the checkpoint, Heap events stop at
the gap start, BackgroundWork zero at the latch, no CommandQueueStart at the checkpoint. The WARP
differential reaches the SAME flip (`j9h-warp1`, 38.3 s) — the latch reproduces on the software
rasterizer, so it is a runtime-level invalid call, not NVIDIA-deferred validation (1 run,
HYPOTHESIS-strength, `docs/evidence/j9h28/summary.md`). Closed-lead record: J8 (slot-19 UAV argument
order) and J9g (section-heap reuse) closed their own walls; do not resurrect the J2-J4 instruments.
The post-J9g path exists because J9g reuses one section heap per section in slot 133
(`CreatePlacedResourceX1`), so checker A's epilogue returns S_OK (MARKDR `eax=0`, `docs/evidence/j9g-sect*`)
and the downstream AV `IMG+0x501f808` is CLOSED (per-call heap opens exhausted the driver at 125
successes on section 0x24f4 — `docs/evidence/j9g-trlong1`). The title now gets ~2.6 s past the marker
pass. Whether the removal is caused by the marker resources (placement offset in the reused section
heap, desc translation) or by a pre-existing invalid call the title only now reaches is UNKNOWN.

## Refuted, do not re-run (evidence in `docs/evidence/j9h28/summary.md` and the dirs it cites)
UAV order (J8, fixed in PROD) · view-desc anomalies SRV/RTV/DSV · null-SRV · buffer-SRV
NumElements=0 · placed-clear · desc-heap capacity (VIEWCAP) · direct resource calls (RESFR) · Map
(J3b) · ECL2X as the cause (J4b) · D3D12Core throws (J4) · PSO family via subst-all (J9h6) ·
SRV-skip · SIG-clamp · all-committed / commit layouts (J9h4) · debug layer as an instrument (J7) ·
DRED (J5, unavailable here) · row-major layout (all 3 forms flip) · root-sig cache and real-device
sink (both land on the init endpoint `0x247af2d`) · late queue-create sink (`j9h-sinkD`: unchanged).
Scatter `IMG+0xf2cc4b` is CLOSED on the current stack (0/10 clean production + 0/3 labelled
DIAG, no code change in E6, cause of disappearance UNKNOWN — `docs/evidence/e6/summary.md`).
The watchdog `IMG+0x2215c35` stays OPEN (see Next).

## Migration track (R1 gate MEASURED)
R0 is the additive C++ scaffold (CMake/Ninja/MSVC, `core/`, MASM trampoline probe). R1 lands the
loader (`loader/inject.cpp` identity + preflight + child env + entry-spin + remote `LoadLibraryW` +
timeout/hang dump, `loader/crash.cpp` VEH+UEF, `loader/proxy_bridge.cpp`, `bridge_launcher`).
Gate: 3/3 bounded runs via `-CppLauncher` identical to the Rust oracle — wall `IMG+0x2474606`, 11
guards 0, `placed=226`, `committed=473`, exit `0x80000003` (`docs/evidence/r1/gate-summary.md`).
R2 ports are MEASURED (201 ctest checks, refdiff 7/7) but the shipped `d3d12_xs.dll` still returns
slot defaults for the three gfx_x typed entries; the devwrap draft is parked at `d8bc1ee`
(`archive/r2-devwrap`) and R2 is frozen until E1k passes on the Rust oracle. Rust stays production
until the R4 flip.

## Closed walls (see HISTORY.md)
rip=0 (P-0027) / 0x555e3b1 (P-0028), 0x1d52fa1 (P-0032), 0xf2cc4b (P-0034), 0x6eb888 (P-0042),
sentinel 0xffffffff00000001 (P-0045), 0x51fbd71 (P-0051), 0x344196 (P-0054), 0x56b69 (P-0059),
`0x5707b8c` and `0xabfe1b` (B3/B4 + D4a), `0x14a6390` (C2), `0x501f808` (J9g), `0xf2cc4b` reopened
(E6, closed by 0/10 production). The B3/B4/C2/D4a
gates are PRODUCTION defaults; the old paths stay reproducible with `-NoReservedOk -NoReserveCommit
-NoAlloc2NoPoison -NoDepthUavXlat -NoHeapFallback`.

## Reproduction (MEASURED best stack == bounded_run.ps1 defaults)
Run: `tools/scratch/bounded_run.ps1 -Tag <id>` (one launch, preflight >= 12 GiB free commit, 60 s
hard kill, 10 s cooldown; the launcher's own timeout is 55 s so the B0 thread dump fires first). It
writes `mode.txt`, `launcher.out/err.txt`, a filtered `typed-extract.txt` and one `summary.txt` line
with mode/exit/wall/duration/placed/committed/scatter/firsttick/survival_ms/fatal/e1k/skipassert/
sentinel/reserve_windows/guards.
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
    RTC_SLOT85_RESERVED_OK=1 RTC_SLOT85_RESERVE_COMMIT=1 RTC_ALLOC2_NO_POISON=1
    RTC_SLOT85_DEPTH_UAV_XLAT=1 RTC_SLOT85_HEAP_FALLBACK=1 RTC_FENCE_MIRROR_MONOTONIC=1
    RTC_DEV_CLEAR_RETRY=1 RTC_DEV_UAV_ARGS=1 RTC_DEV_DEPTH_SRV=1
    RTC_DESC_HEAP_SKIP_ASSERT=1 RTC_SPAN_SKIP_ASSERT=1 RTC_MARK_SKIP_ASSERT=1 RTC_ALLOC_SKIP_ASSERT=1
    RTC_DIAG_CPP_THROW=1 RTC_DIAG_ROOT_SIG=1 RTC_DIAG_FAULT_CTX=1 RTC_DIAG_PAGE_LEDGER=1
    RTC_DIAG_BREAKCTX=1 RTC_DIAG_MEMSET_GUARD=1
    # explicitly OFF by the runner (no stale inheritance): RTC_XG_TILING_EXACT, RTC_XMEM_SCATTER_LOCK,
    # RTC_DIAG_SCATTER_RACE, RTC_DIAG_CREATE_LOG, RTC_POOL_COMMIT, RTC_APU_SKIP_ASSERT,
    # RTC_SLOT25_TRACE, RTC_DIAG_PSO_CREATE, RTC_DIAG_PSO_THREAD, RTC_VT_AUDIT, RTC_DIAG_APU_ONESHOT,
    # RTC_DIAG_VERIFY_CTX, RTC_FENCE_MIRROR_MONOTONIC=0, RTC_DIAG_DEV_WATCH, RTC_DIAG_DRED,
    # RTC_OBJ_FREE, RTC_DIAG_PC_RING, RTC_DIAG_RES_WRAP, RTC_DIAG_TRACE
A/B controls: -LegacyXg -NoMixed -NoAllocExact -NoCmdList -Frames N -Audit -Oneshot -Slot25Trace
-DiagPsoCreate -DiagPsoThread -NoReservedOk -NoReserveCommit -NoAlloc2NoPoison -NoSwizzle
-NoDepthUavXlat -NoHeapFallback -DiagDrainCtx -DiagFenceTrace -DiagVerifyCtx -NoFenceMonotonic
-DiagDevWatch -DiagPcRing -DiagResWrap -DebugLayer -InfoQ -NoComputePso -DiagTrace -CppLauncher.
(DIAG/A-B; no fix may be based on them.) Logs: `%LOCALAPPDATA%/rtc/logs` (substitute.log) and
`%TEMP%/rtc-typed-<pid>.log`. RULE: this stack and bounded_run.ps1 defaults change only together.

## Per-run regression guards (bounded_run reports all of them)
0x1d52fa1=0, 0x555e3b1=0, 0xf2cc4b=0, 0x6eb888=0, 0x51fbd71=0, 0x344196=0, 0x56b69=0, sentinel=0,
PAGENUM unaligned=0, placed>=9, committed 30/30, skipassert logged (console-only). `0x5707b8c`,
`0xabfe1b`, `0x34c0bd`, `0x14a6390` and `0x2474606` are counted separately: wall family, not guards.

## Next (order is the owner's priority: E1k today)
1. **E1 — DONE (REFUTED as an instrument), `docs/evidence/e1-viewskip/summary.md`.** `-ViewSkip` x3
   faults the NVIDIA UMD (`nvwgf2umx+0xad550c`, AV) 2.6-2.7 s in: with the descriptors missing the
   driver dereferences nothing, so the treatment creates its own fault and the latch is never
   reached. The header audit (GDKX `d3d12_xs.h`) shows console RTV/DSV arity/order == PC, so the
   J8-class argument defect does not exist for slots 20/21. Flag and skip handlers deleted.
   E0 closed the placement-offset lead first: 32/226 offsets are 4 KiB-granular under a 64 KiB
   alignment, and the rounding A/B leaves the wall unchanged (`docs/evidence/e0/summary.md`).
2. **E2 — DONE (REFUTED as an instrument), `docs/evidence/e2-signofwd/summary.md`.** 3/3 identical:
   no device loss at all, the title stalls and its own no-progress watchdog fires at
   `IMG+0x2215c35` (deliberate write to address 0) after ~30.8 s. Killing the Signal forward kills
   the workload, so the latch disappears with it — not evidence about the trigger. Two facts kept:
   `0x2215c35` is a no-progress watchdog (same endpoint as the production watchdog stalls, so at
   least some of them are an unsatisfiable wait), and the latch needs continued device use.
3. **E3 — DONE (still confounded, flag deleted), `docs/evidence/e3-nocmdsig/summary.md`.** 3/3 die
   before firsttick at the known pool-commit endpoint `IMG+0x19f4f58`: failing the command-signature
   create removes an object the title needs at init. `RTC_ALLOC_SKIP_ASSERT` did not change the
   confound. No clean ON run is possible with a skip; a future test needs a translation fix against a
   real symptom.
4. **E4 — DONE (REFUTED), `docs/evidence/e4-commitclear/summary.md`.** Dropping the clear on the
   first committed create: 2/3 runs at the production endpoint with guard counts identical to the S0
   baseline (13/28/16), 1/3 at the known init endpoint. The first-attempt clear value is not the
   remover; the gate and its switch are deleted.
5. **E5 — WARP differential: DONE at 1 run** (same flip on WARP, see Current wall). One more run
   only if a discriminator needs the contrast.
6. **E6 — DONE (CLOSED by disappearance), `docs/evidence/e6/summary.md`.** 0/10 clean production
   (S0 + `e6-prod1..9`) and 0/3 labelled DIAG runs hit `f2cc4b`; no current-stack failing trace
   was captured, so no diff and no code change. Historical failing traces are from older stacks.
   E1k remains OPEN at `2474606`.
7. **Watchdog `IMG+0x2215c35`**: E0 proved the existing hang dumps carry thread START addresses
   only (no RIP, no stacks; every title worker resolves to the `std::thread` trampoline
   `IMG+0x2215ea0`), so H-WD is neither confirmed nor refuted (`docs/evidence/e0/summary.md`).
   Next instrument: a stack-walking hang dump in the launcher (cold, hang timeout only). No wait-type
   verdict may be written before it exists; disabling the title watchdog is not a fix.
8. Machine hygiene: free VA declines ~0.5-1 GiB/run (OpenExistingHeapFromFileMapping whole-section
   charge, external lowtide-vi precedent, reboot-only cure). Preflight refuses below 12 GiB; do not
   run big file-section probes; reboot between series when the drift bites.
A run with `fatal=0` after firsttick and `survival_ms >= 2000` is a PASS-candidate; confirm 5/5
before tagging. The phase after E1k is E2 (present hook, `F` line, p50/p95/p99) — but no frame may
be promised before P1b (console PSO microcode needs the GFX10 translator).

## Risks (top)
- **P1b is the real blocker for a picture.** Console PSO cache is RDNA2 microcode (unusable on
  NVIDIA), `shaders.rpf` is RPF9-encrypted, no DXIL via ReadFile/inflate. Clean-room GFX10->DXIL is
  a multi-session subsystem; the fast path is vendoring the reference translator, which forces
  MIT -> GPL-3.0-or-later. That licence decision is the owner's (D1, ROADMAP). Do not promise a
  frame before it.
- **Quality debts with expiry phases** (AGENTS §0a): `RTC_APU=2` silent bridge -> P3 (real APU/DSP
  decode; a silent bridge may not survive the sound gate); `RTC_DEV_COMPUTE_PSO_SUBSTITUTE=0x9568`
  (garbage if dispatched) -> P1b; zeroed UAV descriptors (J8) -> P1b staging.
- F2/F3/G2: PC `GetCompletedValue` on the title's shared fences returns `u64::MAX` in-game while a
  fresh local PC fence returns 0/7 (MEASURED `fence_probe`). G2 proved the mirror really was `-1`;
  the stale PC fence object feeding it is unidentified. G3's monotonic clamp removes branch A and
  exposes `DXGI_ERROR_DEVICE_REMOVED` at `IMG+0x4e9b68d` (source UNKNOWN).
- D4a: a committed fallback resource has a DIFFERENT GPU VA than the console ResourceLocation —
  enough for E1k create/survival, not for a finished frame (P1b/E2 work).
- `RTC_SLOT85_RESERVE_COMMIT` commits a 64 KiB window per reserved placement with no honest
  eviction hook; windows are counted (`reserve_windows=N`) and released only at process exit.
- `RTC_SLOT85_HEAP_CACHE` keeps one PC heap per allocation base for the process lifetime, never
  freed while the cache lives; free commit drifts ~0.2-0.3 GiB/run. Long-session teardown is S10.2.
- `RTC_D3D12_DEBUG=1` moves the fatal to `IMG+0x247af2d` at ~18 s (MEASURED b4-debug): a
  perturbation, not a verdict source for the create wall.
- Three console-only asserts are skipped (DESC_HEAP/SPAN/MARK), each hit logged and counted. The
  MARK checker (`IMG+0x131a270`) still reports false hits on object types other than the J9g family,
  cause UNKNOWN; the marking tail is proven innocent (markret A/B).
- 3 of 7 recent runs hang after the fatal instead of exiting (runner kills the tree at 60 s, exit
  recorded as `killed`, never as a pass). Cause UNKNOWN.
- `IMG+0x25a087d` (P-0046) remains an alternate endpoint that can reappear; guard counts keep it
  visible. W1 (`IMG+0x1712b25`, memset of 2.19 MB to 0x217800) is not reached now, open and
  unmeasured.
