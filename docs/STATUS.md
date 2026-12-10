# STATUS — bridge_core_2

Updated: 2026-12-09 (J9g: slot-133 section heaps reused per section — checker A now succeeds
(S_OK), 501f808 closed; device loss 0x2474606/0x887A0001 returns on the new path at ~41 s).
This file wins over every other document.
One line per closed wall: docs/HISTORY.md. Knowledge/contracts: SKILL.md. Flag registry: docs/FLAGS.md.
Code history: git log. Session narrative is NOT kept here (AGENTS.md §3).

## Phase
E1k — the image must live past its first tick. Exit criterion: the process living >= 2 s past the
`E1K firsttick` marker on ALL threads. Runner `fatal` counts UNHANDLED events only (UEF +
distinct AV/int3 events not VEH-skipped; skipped console asserts and guard-skipped
memset-null calls are handled, not fatal — J9 refinement 2026-12-09). MEASURABLE since A1: firsttick/VEH/UEF lines carry `t_ms`
(GetTickCount64, process-wide), the launcher prints `T0 tick_ms` and `TARGET exit_code`, and
bounded_run reports `survival_ms`/`fatal`/`e1k`. `IDENT` and `PATCH` are confirmed. Per-export
`PFIRST` is NOT the gate.

## Migration track (R1 gate MEASURED)
R0 is the additive scaffold (CMake/Ninja/MSVC, `core/`, MASM trampoline probe). R1 now lands the
loader: `loader/inject.cpp` (sha256/size identity, preflight commit, proxy x64-PE preflight, child
env block with `proxy_dir` on PATH + `RTC_PROXY_DIR`, CreateProcess(SUSPENDED), entry-spin, remote
`LoadLibraryW` + `rtc_layer_bootstrap`, run timeout + hang dump, `TARGET`/`COMMIT` lines),
`loader/crash.cpp` (VEH + UEF, `IMG+off` describe, GPR sampling), `loader/proxy_bridge.cpp`
(`PROXY`/`PFIRST`/`PT` from `rtc_proxy_info`) and the `bridge_launcher` exe.
Gate: 3/3 bounded runs via `bounded_run.ps1 -CppLauncher` are identical to the Rust oracle — wall
`IMG+0x2474606`, all 11 guards 0, `placed=226`, `committed=473`, exit `0x80000003`
(MEASURED `docs/evidence/r1/gate-summary.md`, `r1-cpp{1,2,3}`). `tools/verify.ps1` ALL PASS incl.
ctest (22 C++ unit tests); gate summary `docs/evidence/r1/gate-summary.md`. Production is still the Rust
stack until the R4 flip.
R2 ports (MEASURED: `bridge_tests.exe` 201 tests, 0 failures, 2026-12-09; refdiff export tables +
slot metadata identical to the Rust oracle on 7/7 modules): handler bodies ported for cred_x,
chad_x, audio_x, apu_x, gfx_extra, alloc_shim (+ diag_veh, heapwrap, reswrap, verify_ctx,
alloc_info, typed_root_sig, typed_gfx pure parts, objwrap). Still scaffold in the shipped
`d3d12_xs.dll`: the three gfx_x typed entries return slot defaults (`handlers/gfx_x.cpp`) —
the real bodies are linked only into `bridge_tests`. The devwrap port is PARKED on branch
`wip/r2-devwrap` (d8bc1ee, not in CMake): R2 hands are frozen until E1k passes on the Rust
oracle (review decision 2026-12-09). Clean-HEAD C++ build fixed in b79fd69 (it previously
failed: `reswrap.cpp` called an undeclared `heapwrap::caller_desc`). The R2 gate (refdiff +
`check` 0 missing + 3/3 guards) closes only when the C++ DLLs run the full stack.

## Current wall (MEASURED, S0 baseline 2026-12-10)
Baseline run `s0-baseline` (production stack, free 37.8 GiB): wall `IMG+0x2474606`,
`firsttick=1`, `survival_ms=43156`, `fatal=8`, guards `2474606=13`, `131a2ad=28`, every other
guard 0, `skipassert=16`, process hung after the fatal and was killed at 60 s. This is the parity
reference for every mechanical step below.
`IMG+0x2474606` device loss again (`0x887A0001`), on the new path: J9g reuses one section heap
per section in slot 133 (`CreatePlacedResourceX1`), so checker A's epilogue call now returns
S_OK (MARKDR `eax=0`, out written; evidence `docs/evidence/j9g-sect*`), the marker int3 drops
603 -> ~28 guard lines, and the downstream AV `IMG+0x501f808` is CLOSED (it was the null
out-slot left by the old per-call heap opens: 125 successes on section 0x24f4, then
`OpenExistingHeapFromFileMapping` = E_OUTOFMEMORY on every marker call — measured in
`docs/evidence/j9g-trlong1`). The title now gets ~2.6 s past the marker pass (survival ~41 s)
and the device is removed (`DEVREMOVED reason=0x887a0001`), aborting at the same trap as
pre-J8. Frozen-ring captures (J9h: ring freezes on the flip, poll 1 ms) put the flip after
the slot-133 placements, during title-internal work, not inside the RTV/UAV burst; SRV
desc-vs-resource anomalies are REFUTED (checker with header-correct offsets logs none).
Whether the removal is caused by the newly-created marker resources (placement offset in
the reused section heap, desc translation) or by a pre-existing invalid call the title only
now reaches is UNKNOWN.
Watchdog `IMG+0x2215c35` (title 30 s hang watchdog; stall cause UNKNOWN) and scatter
`IMG+0xf2cc4b` early deaths (~1/3 of runs) remain open as before. No post-J8 run has
`fatal=0` yet. Closed-lead record for the original 2474606 wall (J8: slot-19 UAV argument
order, commit 120d65b — do not resurrect the J2-J4 instruments):
J3a (MEASURED `docs/evidence/j3/summary.md`): the dedicated N=64 monotonic `exec_ring` dumped at
`DEVLOST` was `(empty)` in 5/5 runs (`-DiagDevWatch -DiagResWrap`); no forwarded PC submit can be
named and the synchronous submit gate was not added (zero events, would perturb timing). Endpoint
and guards are unchanged; the leading candidate is a fault outside our wrapped PC queue, including
console slot `0x23` (`E_NOTIMPL`) / D3D12Core. `Map` stays a correctness defect, not a proven cause.
J3b (MEASURED `docs/evidence/j3b/summary.md`): the `Map` failure is NOT the cause — with the PC
`Map` never issued the wall is identical in 9/9 runs (guards unchanged, `placed=226`,
`committed=473..474`), and both honest translations are rejected by the PC API on these textures
(`ReadFromSubresource`/`WriteToSubresource` `hr=0x80070057`; UPLOAD-heap create `0x80070057`
474/474). No staging gate ships: a `Map` that returns `S_OK` without a commit is a fake success.
The two textures stay a P1b/P4 correctness item (copy-queue upload, not CPU Map).
J4 (MEASURED `docs/evidence/j4/summary.md`, offline `tools/throw_report.py` over 10 captured
logs, no new launch): the D3D12Core-throw lead is REFUTED as the removal cause — no captured
throw carries `0x887a0001` (distinct HRESULTs are `0x80070057`/`0x8007000e` from before
firsttick, plus `0x887a0005` bursts that are a post-loss symptom: in `j3-exec{2,3}` all of them
follow the `DEVREMOVED` observation with the wall unchanged); every decoded type is
`.?AV_com_error@@`, thrown and caught inside D3D12Core/d3d12, so no SEH-shield branch either.
The old "32 throws/run unexplained" line is superseded: 1452–1464 `CPPTHROW code=` lines/run
across six VEH handlers (physical count bounded [253–260, total]).
J4 Branch B (MEASURED `docs/evidence/b2-ecl2x/summary.md`): the console slot `0x23` contract is
now measured (count ∈ {1,2}, flags ∈ {0, NO_SWITCH_BUFFER|CHAIN_SEGMENTS}, token monotonic
1→276 in pairs; GDKX `d3d12_xs.h`), and a faithful gated translation (PC submit + token fence)
is REFUTED 5/5 ON vs 3/3 OFF — guard `IMG+0x1d52fa1` revives and `placed` collapses 226→3,
exactly like D4b. The breakage is PC execution of console-recorded list contents (P1b-class),
not token/flags. Gate code and flags were deleted in the same step; nothing shipped.
Contracts and refuted paths: SKILL.md §5. Evidence: `docs/evidence/e1..e4/`, `f1..f3/`, `g1..g3/`,
`h1/`, `h2/`, `i1/`, `i2/`, `j1/`, `j2/summary.md`, `j2-reswrap-off1..3/`, `j2-reswrap-on1..5/`,
`j3/`, `j3b/`, `j4/`, `b2-ecl2x/`, `r0/`, `r1/`.

## Closed walls (see HISTORY.md)
rip=0 (P-0027) / 0x555e3b1 (P-0028), 0x1d52fa1 (P-0032), 0xf2cc4b (P-0034), 0x6eb888 (P-0042),
sentinel 0xffffffff00000001 (P-0045), 0x51fbd71 (P-0051), 0x344196 (P-0054), 0x56b69 (P-0059).
`0x5707b8c` and `0xabfe1b` (B3/B4 + D4a fresh-region variant), `0x14a6390` (C2): closed behind
gates that are now PRODUCTION defaults; the old paths remain reproducible with -NoReservedOk /
-NoReserveCommit / -NoAlloc2NoPoison / -NoDepthUavXlat / -NoHeapFallback.

## Reproduction (MEASURED best stack == bounded_run.ps1 defaults)
Run: `tools/scratch/bounded_run.ps1 -Tag <id>` (one launch, preflight >= 12 GiB, 60 s hard kill,
10 s cooldown; the launcher's own timeout is 55 s so the B0 thread dump fires before the kill). It
writes `mode.txt`, `launcher.out.txt`, `launcher.err.txt`, a filtered `typed-extract.txt`
(the raw per-call `typed.log` stays in `%TEMP%`, never committed) and one `summary.txt` line with
mode/exit/wall/duration/placed/committed/scatter/firsttick/survival_ms/fatal/e1k/skipassert/sentinel/
reserve_windows/guards.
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
    # C3: proven contract fixes, now production defaults
    RTC_SLOT85_RESERVED_OK=1 RTC_SLOT85_RESERVE_COMMIT=1 RTC_ALLOC2_NO_POISON=1
    # C5: 0x14a6390 closed 5/5 ON vs 4/5 OFF; -NoDepthUavXlat reproduces the old wall
    RTC_SLOT85_DEPTH_UAV_XLAT=1
    # D4a: fresh-region heap-open failure -> committed texture (5/5 ON vs 3/5 OFF).
    RTC_SLOT85_HEAP_FALLBACK=1
    # S4: fence mirror monotonic clamp is the honest console contract (no -1, no
    # regression; G3 branch-A hits -> 0). -NoFenceMonotonic is the A/B control.
    RTC_FENCE_MIRROR_MONOTONIC=1
    # J6: committed creates retry once without OptimizedClearValue on E_INVALIDARG
    # (PC rejects many console clears; kill-switch RTC_DEV_CLEAR_RETRY=0).
    RTC_DEV_CLEAR_RETRY=1
    # J8: slot19 UAV creation NOT forwarded to PC (console counter-before-desc
    # arg order removed the device; even corrected forwarding crashes init —
    # descriptors stay title-zeroed until P1b staging; kill-switch RTC_DEV_UAV_ARGS=0
    # restores verbatim forwarding).
    RTC_DEV_UAV_ARGS=1
    # J9h: depth-format SRVs rewritten to R32_FLOAT on 32-bit depth resources and
    # not forwarded otherwise (incl. null-resource; offline probes: forwarded depth
    # SRVs remove the device instantly on this driver); kill-switch
    # RTC_DEV_DEPTH_SRV=0 (-NoDepthSrv A/B control).
    RTC_DEV_DEPTH_SRV=1
    # console-only assert skips (ABI translation, logged on every hit as `VEH skip console assert`):
    RTC_DESC_HEAP_SKIP_ASSERT=1 RTC_SPAN_SKIP_ASSERT=1 RTC_MARK_SKIP_ASSERT=1 RTC_ALLOC_SKIP_ASSERT=1
    # DIAG-cold (fire only on fault/init, no per-call hot trace):
    RTC_DIAG_CPP_THROW=1 RTC_DIAG_ROOT_SIG=1 RTC_DIAG_FAULT_CTX=1 RTC_DIAG_PAGE_LEDGER=1
    RTC_DIAG_BREAKCTX=1
    # explicitly OFF by the runner (no stale inheritance): RTC_XG_TILING_EXACT, RTC_XMEM_SCATTER_LOCK,
    # RTC_DIAG_SCATTER_RACE, RTC_DIAG_CREATE_LOG, RTC_POOL_COMMIT, RTC_APU_SKIP_ASSERT,
    # RTC_SLOT25_TRACE, RTC_DIAG_PSO_CREATE, RTC_VT_AUDIT,
    # RTC_DIAG_APU_ONESHOT, RTC_DIAG_VERIFY_CTX (G2 cold DR; enable only with -DiagVerifyCtx),
    # RTC_FENCE_MIRROR_MONOTONIC=0 (S4 prod default is 1; -NoFenceMonotonic A/B control),
    # RTC_DIAG_DEV_WATCH (H2 cold watchdog; enable only with -DiagDevWatch),
    # RTC_DIAG_DRED (J5 DRED breadcrumbs/page-fault dump at DEVLOST; enable only with -DiagDred -DiagDevWatch),
    # RTC_OBJ_FREE (S10 gated wrapper-box free; enable only with -ObjFree A/B),
    # RTC_DIAG_PC_RING (J1 atomics-only PC-call ring; enable only with -DiagPcRing)
    # RTC_DIAG_RES_WRAP (J2 vtable-hook on resource/heap out-params; enable only with -DiagResWrap)
    # RTC_DIAG_MEMSET_GUARD=1 (J9 VEH skip of VCRUNTIME memset-to-null from title image; kill-switch =0)
    # RTC_DIAG_TRACE (per-call typed trace in typed_common::trace/devwrap emit+subst_log/runtime WriteFile;
    # default OFF — the production stack; -DiagTrace for evidence runs that need per-call lines.
    # Cold trace_try lines (VEH/firsttick/DEVLOST/PAGENUM) stay always-on; with trace OFF the runner
    # reports placed/committed/scatter_ok/reserve_windows=-1 (n/a, no source lines))
A/B controls: -LegacyXg -NoMixed -NoAllocExact -NoCmdList -NoBridge -Frames N -Audit -Oneshot
-Slot25Trace -DiagPsoCreate -DiagPsoThread -NoReservedOk -NoReserveCommit -NoAlloc2NoPoison
-NoSwizzle -NoDepthUavXlat -NoHeapFallback -DiagDrainCtx -DiagFenceTrace -DiagVerifyCtx
-NoFenceMonotonic -DiagDevWatch -DiagPcRing -DiagResWrap -DebugLayer -InfoQ -NoComputePso -DiagTrace
-CppLauncher (R1: run the C++ `bridge_launcher` instead of the Rust oracle).
(DIAG/A-B; no fix based on them).
    # -InfoQ = debug layer mode 2 (breaks cleared) + continuous info-queue drain in -DiagDevWatch.
    # -NoComputePso = I2 A/B control: RTC_DEV_COMPUTE_PSO=0 (never reaches firsttick).
Logs: %LOCALAPPDATA%/rtc/logs (substitute.log) and %TEMP%/rtc-typed-<pid>.log.
RULE: this stack and bounded_run.ps1 defaults change only together, in one commit.

## Per-run regression guards (bounded_run reports all of them)
0x1d52fa1=0, 0x555e3b1=0, 0xf2cc4b=0, 0x6eb888=0, 0x51fbd71=0, 0x344196=0, 0x56b69=0, sentinel=0,
PAGENUM unaligned=0, placed>=9, committed 30/30, skipassert logged (console-only). `0x5707b8c`,
`0xabfe1b`, `0x34c0bd`, `0x14a6390` and `0x2474606` are counted separately: wall family, not guards.

## Next
Owner standing directive 2026-12-09 (AGENTS.md §0a): work continuously until E1k honestly
passes; proof of done is a screenshot of the real main menu (blank screen does not count).
E1k gate still open: no post-J8 run has `fatal=0` (every run dies at 2474606 ~41 s, the watchdog
~49 s, or early scatter/span variance). Leads in order:
1. IMG+0x2474606 post-J9g: DXGI_ERROR_INVALID_CALL (0x887A0001) latches ~610-625 ms after the
   last device call AND last scatter map of the loading burst, in a window with ZERO calls on
   every instrumented channel (complete PcRing incl. all overrides, REALDEV vtable hook on the
   real device/queues, phys scatter ring; title threads all waiting per FLIPTHR). Refuted by
   A/B: view descs, null/NumElements/depth SRV handling, placed-clear drop, descriptor-heap
   capacity, direct resource calls, GetDevice on wrapped children, marker placements redirect,
   texture alignment rounding, committed-layout strip, burst placements -> committed (gate
   engaged from call #3901, flip unchanged), no-swizzle placed layout (flip unchanged),
   all-committed zero-opens (confounded: dies at allocator-null IMG+0x2474680 first).
   Title does use the real device (6 queue creates + 46 signals at init, zero executes).
   Debug-layer INFOQ names placed-layout violations (ids 0x257/0x27e/0x2d4) but perturbs the
   title to a ~2.5 s exit. DRED is structurally blind (no submits). Offline: burst desc classes
   on committed/DEFAULT-placed clean 120 s; 3000 placed buffers on address heap clean 180 s;
   VirtualFree inside live address heap refused gle=87 by NVIDIA too. External research
   (2026-12-09, cited): H1 NVIDIA deferred finalization of OpenExistingHeapFromFileMapping
   heaps (lowtide-vi measured whole-section commit charge persisting past process exit on
   NVIDIA — matches our free-VA decline ~0.5-1 GiB/run, reboot-only cure); H2 cross-adapter
   layout/flag violations latched at driver finalization. Next: (a) rowmajor-layout A/B needs
   clean-machine runs (owner rebooted 2026-12-09: free VA ~51 GiB restored; NVIDIA
   FileMapping charge refills ~0.5-1 GiB/run — DO NOT run big file-section probes,
   defer8 charged ~5 GiB persistently). POST-REBOOT ORDER:
   (1) HRDR done: entry ring budget-burned by spam caller IMG+0x193e2e4 (exact-tid
   budget now); HRDR2 identified checkpoint object = real D3D12Core device via DXGI
   GetDevice (retry loop x VEH tax — instrument retired);
   (2) rowmajor-layout A/B REFUTED (rowmajB5 flip unchanged — all 3 layout forms flip);
   (3) WARP differential: low-commit runs were confounded (warpB/B2, init span assert); the
   endpoint-preserving run `j9h-warp1` (180 s timeout, 17.3 GiB free) reaches the SAME
   `0x2474606` flip at 38.3 s — the latch reproduces on the software rasterizer, so it is a
   runtime-level invalid call, not NVIDIA-deferred validation (1 run: HYPOTHESIS-strength,
   `docs/evidence/j9h28/summary.md`);
   (4) no-framepace CONFOUNDED (init death IMG+0x2478dee — framepace hooks load-bearing);
   (5) all-committed zero-opens REFUTED H1/H3 (allcB2 flip with zero heap opens);
   (6) SRV-skip, SIG-clamp REFUTED; cmdsig family empty (5 creates/run);
   (7) PSO family REFUTED: PSO-skip gate confounded (title throws at init on failed
   creates); subst-all gate (every create = cached blob repeat) flips unchanged
   (substallA). Root-sig-cache and real-device-sink discriminators closed as perturbations
   (both land on the init endpoint `0x247af2d`); offline PSO replay retired (driver throws
   on the recorded root/blob pairs; the in-game title catches the same throws itself).
   Digest: `docs/evidence/j9h28/summary.md`. Census (censusB): compute PSO 2742, SRV 7406, DSV 1094, RTV 577,
   cmdlist 625, CheckFeatureSupport 3625, rootsig 106, cmdsig 5 per run.
   ETW done (owner elevated run etwrun2, 2026-12-09): D3D12-provider stream has a
   612 ms silent gap ending at the checkpoint (last Heap event at gap start);
   BackgroundWork ZERO events near latch (only init); no CommandQueueStart at
   checkpoint (create fails before driver queue creation). Setter leaves no
   footprint in captured providers (D3D12/DXGI/DxgKrnl@0x1f). Offline PSO replay
   blocked: driver throws C++ exception on correct root/blob pairings (probe has
   no SEH) — in-game most PSO creates throw+caught by title (CPPTHROW ~1450/run).
   (b) elevated ETW capture script filed at
   `docs/evidence/j9h-etw1/run_capture.ps1`; (c) WARP differential. Pack filed at
   `docs/evidence/j9h-external/summary.md`. Owner rule: GDKX fully vendored at `gdkx/` (headers + Markdown docs, manifest `gdkx/README.md`).
2. Watchdog stall (IMG+0x2215c35): why the main loop stalls after the marker pass (thread stacks
   at stall from the launcher hang dump; suspect an unsignalled fence/frame wait — disabling the
   title watchdog itself is not a fix).
3. Scatter IMG+0xf2cc4b intermittence (~1/3 early deaths, worse at low free commit): canonical
   split order implemented in ensure (unmap whole view -> prefix splits -> replace; offline
   matrices gle-logged in tools/scratch/placeholder_matrix{,2}.rs); needs a clean-machine
   sample series at high free commit to verdict. Machine free VA declining ~0.5-1 GiB/run
   (17-18 GiB at last check 2026-12-09): external precedent (lowtide-vi, NVIDIA) attributes
   persistent whole-section commit charge to OpenExistingHeapFromFileMapping — reboot-only
   cure; every verdict series is confounded until then.
A run with no fatal after firsttick and `survival_ms >= 2000` is a PASS-candidate; confirm 5/5
before tagging; the phase after E1k is E2 (present hook, `F` line, p50/p95/p99). No
debugger-level instrument is armed (AGENTS §1: it perturbs timing).

## Risks (top)
- F2/F3/G2 debt: PC `GetCompletedValue` on the title's shared fences returns `u64::MAX` in-game while
  a fresh local PC fence returns 0/7 (MEASURED `fence_probe`). G2 proved the mirror really was `-1`
  at the comparison; the stale PC fence object that feeds it is still not identified. F3's partial
  sentinel suppression did NOT close the wall and that gate was deleted; do not resurrect it as a
  fix without a new A/B verdict. G3's monotonic clamp removes branch A but exposes
  `DXGI_ERROR_DEVICE_REMOVED` at `IMG+0x4e9b68d`; that HRESULT's source is UNKNOWN.
- Refuted D4b/B2 gates: PC `ExecuteCommandLists` for console `ExecuteCommandLists2X` revives
  `IMG+0x1d52fa1` and collapses `placed` 226→3 (D4b 3/3 plain; B2 5/5 with the measured
  token/flags contract emulated via PC submit + token fence, `docs/evidence/b2-ecl2x/`). The
  blocker is console-recorded list contents on PC (P1b), not token/flags. Do not resurrect it
  as a "cheap fix".
- D4a debt: a committed fallback resource has a DIFFERENT GPU VA than the console ResourceLocation.
  It is enough for E1k create/survival, not for a finished frame; full VA mapping is P1b/E2 work.
  Only ON runs that actually meet a fresh reserved region exercise the branch (1/5 in the A/B set).
- `RTC_SLOT85_RESERVE_COMMIT` commits a 64 KiB window per reserved placement; there is no honest
  eviction hook, so the windows are COUNTED (`reserve_windows=N` in summary) and released only when
  the process exits. Revisit before E5.
- `RTC_D3D12_DEBUG=1` moves the fatal to `IMG+0x247af2d` at ~18 s (MEASURED b4-debug); it is a
  perturbation, not a verdict source for the create wall.
- J6 (2026-12-09, `docs/evidence/j6/summary.md`): the checked-create ledger shows forwarded
  creates are clean except exactly at the wall: the alternate endpoints are title asserts on a
  failed create (`0x80070057` DS|UAV 2048² on ledger2's last entry — probe-isolated to a
  non-null OptimizedClearValue, S8 retry-without-clear fix landed; committed-fallback
  `0x8007000e` E_OUTOFMEMORY on diag1's create #218 -> `IMG+0x1647d03`). Machine free commit
  drifted 14.4 -> 12.3 GiB during the 2026-12-09 session (runner floor is 12 GiB) and later
  recovered to ~23 GiB, where s8-clear2 reproduced the dominant endpoint with full counts
  (placed=226 committed=473): the OOM endpoint is a machine-commit-pressure transient —
  check host load before blaming the layer; the dominant `0x2474606` endpoint still has no
  failing forwarded create before DEVLOST.
- `RTC_SLOT85_HEAP_CACHE` keeps one PC heap per allocation base for the process lifetime; never
  freed while the cache lives. Fine for short runs; revisit for long sessions (heap debt).
  Free commit drifts ~0.2-0.3 GiB per run (30.8 -> 30.0 GiB over four runs).
- 3 of 7 recent runs hung after the fatal instead of exiting (runner kills the tree at 60 s). Cause
  UNKNOWN; the runner records `exit=killed`, so a hang is never mistaken for a pass.
- `RTC_DEV_COMPUTE_PSO_SUBSTITUTE` computes garbage if dispatched; RT-only DIAG-grade; gone before E5.
- P1b core: console PSO cache is RDNA2 microcode (unusable on NVIDIA); shaders.rpf is RPF9-encrypted;
  no DXIL via ReadFile/inflate (the hooks were removed in A2). The clean-room path is a GFX10 ISA
  translator (larp precedent, GPL, multi-session). Do not promise a frame before it.
- Three console-only asserts are skipped (DESC_HEAP/SPAN/MARK); each hit is logged and counted.
  MARK: the checker at IMG+0x131a270 failed via slot 133 returning E_OUTOFMEMORY (per-call
  section-heap opens exhausted the driver; J9g reuse fixes the 0x981 family — MARKDR S_OK).
  Remaining false hits are other object types, cause UNKNOWN; fallthrough marking proven
  innocent by the markret A/B.
- `IMG+0x25a087d` (P-0046) and the intermittent `0xf2cc4b` (~1/3 of J9f-series runs) are alternate
  endpoints that can reappear; the guard counts keep them visible.
- W1 (`IMG+0x1712b25`, memset of 2.19 MB to 0x217800) is NOT reached now; open and unmeasured.
- The `0xE06D7363` D3D12Core `_com_error` throws are decoded (J4): `0x80070057`/`0x8007000e`
  from before firsttick, caught inside D3D12Core, not the removal reason; what exactly
  D3D12Core rejects-and-recovers there is a detail-level UNKNOWN, not an E1k lead.
