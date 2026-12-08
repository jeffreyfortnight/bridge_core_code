# STATUS — bridge_core_2

Updated: 2026-12-08 (D0–F4: W-heap closed by D4a; W-fatal still open after F1–F3). This file wins
over every other document.
One line per closed wall: docs/HISTORY.md. Knowledge/contracts: SKILL.md. Flag registry: docs/FLAGS.md.
Code history: git log. Session narrative is NOT kept here (AGENTS.md §3).

## Phase
E1k — the image must live past its first tick. Exit criterion: the process living >= 2 s past the
`E1K firsttick` marker on ALL threads. MEASURABLE since A1: firsttick/VEH/UEF lines carry `t_ms`
(GetTickCount64, process-wide), the launcher prints `T0 tick_ms` and `TARGET exit_code`, and
bounded_run reports `survival_ms`/`fatal`/`e1k`. `IDENT` and `PATCH` are confirmed. Per-export
`PFIRST` is NOT the gate.

## Current wall (MEASURED, D2/D4a)
`IMG+0x2474606` — abort/terminate trap (`call qword [IMG+0x67939c8]; int3`, D2). It is now the
dominant endpoint: 5/5 D4a ON runs and 2/5 OFF controls end there with every other guard 0;
`survival_ms` 21.9-22.5 s, still `e1k=OPEN-fatal`. Last typed line before the trap repeatedly includes
`OBJ QUEUE slot=0x23 ... E_NOTIMPL` (`ExecuteCommandLists2X` per GDKX header, D2), but D2 verdict is
V-C: same-thread causality is NOT proved. **D4b refuted V-A**: a gated PC translation of that slot
did not remove the wall (0/4 runs) and revived `IMG+0x1d52fa1` in 3/3 clean runs; the gate and code
were deleted (docs/evidence/d4b/). E1 named the abort condition as `[result of vtable slot 12] == -1`
on a tagged bucket object; E2 measured that object's owner as `d3d12_xs.dll` (ours) and `[rdi] =
0xffffffffffffffff`; E3 found no same-thread release of it in the 16-entry ring; E4's keepalive A/B
refuted premature free (0/3 ON remove the wall, 3/3 OFF identical, gate deleted). F1 MAP-resolved
slot 12 to our `fence_get_gpu_address` (Kind=Fence, GDKX `GetGpuAddressX`); F2 traced `u64::MAX`
into the mirror from `mirror_poller` with PC `GetCompletedValue == u64::MAX` (PC slots verified by a
local fence probe); F3's gate kept the mirror valid (`0x356`) at the int3 but the wall stayed 12/12.
G1 corrected the interpretation: `0x10a2a0` preserves `rdi`, so branch A compares `[mirror] == -1`
at `0x4fb0b4c`; the `rdi=0x99c` seen at the int3 is the abort reporter's LIVE register, not the
compared one. G2's one-shot DR0 at `0x4fb0e24` then captured the compared value BEFORE the abort
reporter: `rdx=-1`, `rdi=` our fence mirror, `[rdi]=-1`, `mirror_match=true`, while F3's later int3
dump was `0x356`. This confirms V-RACE: the mirror is compared and was `-1` at the branch; its
source is F2's stale PC fence (`GetCompletedValue=u64::MAX` through `mirror_poller`). Why that
fence object is stale is still UNKNOWN. G3's gated monotonic clamp removed that branch A
(armed DR0, zero branch-A hits) but the same `IMG+0x2474606` int3 now comes through
`IMG+0x4e9b68d <- IMG+0xba37bd` with `rbx=0x887A0005` (`DXGI_ERROR_DEVICE_REMOVED`); the gate
stays default OFF and unpromoted because E1k is not closed. H1 reframed both symptoms as
downstream of an earlier PC device loss: cold `GetDeviceRemovedReason` at the wall measured
`reason=0x887A0001` (`DXGI_ERROR_INVALID_CALL`), and `IMG+0xba37b1` is PC `ID3D12Resource::Map`
(slot 8), not the root. H2's cold watchdog caught the first transition 24.4 s after firsttick;
the GPU ring shows a substitute-PSO burst before firsttick and a D4a committed fallback ~10 s
before the loss, but no `EXEC` event on our queue wrapper, so the root is still UNKNOWN and no
H3 fix is promoted. I1 added a continuous info-queue drain (`-InfoQ -DiagDevWatch`, mode 2,
breaks cleared): two runs logged exact ERROR texts naming `CreateComputePipelineState`
root-signature mismatch and illegal `CreatePlacedResource` swizzle/MSAA/cross-adapter layouts,
but **no `DEVLOST` occurred** — debug layer moved the endpoint to the known `0x247af2d`/`0x87d`
family. I2 correlated those texts to our slot-0x85 swizzle translation and the compute-PSO
translation; the production A/B `-NoSwizzle` still produced `DEVLOST reason=0x887a0001`
(refuting swizzle as a sufficient cause), while `-NoComputePso` never reached firsttick
(invalid OFF control). No V-verdict, no I3 gate, no flag promoted. J1 then added a gated atomics-only PC-call ring
(`-DiagPcRing`, 1024 calls + 64 creates with call-time desc snapshots) on the production stack:
the last calls before `DEVLOST` are `CreateShaderResourceView`/`CreateUnorderedAccessView` at
the removal millisecond, the last slot-`0x85` create is a reporter after the int3
(`hr=0x887a0005`), and the typed line just before the wall is `OBJ QUEUE slot=0x23 ...
E_NOTIMPL`. No invalid PC device call through our forwarder precedes the loss; V-DIRECT
(title-side/direct resource call) is the remaining hypothesis, not a verdict. See
`docs/evidence/i1/`, `docs/evidence/i2/`, `docs/evidence/j1/`, `docs/evidence/e1/`..`e4/`,
`docs/evidence/f1/`..`f3/`, `docs/evidence/g1/`, `docs/evidence/g2/`, `docs/evidence/g3/`, `docs/evidence/h1/`, `docs/evidence/h2/`.

`IMG+0x5707b8c` (fresh-region heap-open family) is CLOSED by D4a: D1's corrected local probe
(PC slot 48, sanity S_OK) measured that the API needs the WHOLE region committed; D3 caught the
failing create on the wall thread; `RTC_SLOT85_HEAP_FALLBACK` creates a committed texture instead of
returning E_INVALIDARG. 5/5 ON have 0 occurrences, OFF reproduces it in 3/5. `IMG+0x14a6390` is
closed by C2/C5 (DS|UAV conflict + illegal DS state; 5/5 ON, 4/5 OFF). B3 gates and the depth/UAV
translation are production defaults; old paths remain A/B controls. See `docs/evidence/c1/`,
`docs/evidence/c2/`, `docs/evidence/d1/`, `docs/evidence/d3/`, `docs/evidence/d4a/`.

Post-fatal hang (C4): the launcher now resolves thread starts against the TARGET module snapshot;
the old dump classified statically as 46 title threads / 15 system modules / 28 unresolved. Cause
of not exiting is UNKNOWN; no fix, no hardware setting changed. See `docs/evidence/c4/summary.md`.

## Closed walls (see HISTORY.md)
rip=0 (P-0027) / 0x555e3b1 (P-0028), 0x1d52fa1 (P-0032), 0xf2cc4b (P-0034), 0x6eb888 (P-0042),
sentinel 0xffffffff00000001 (P-0045), 0x51fbd71 (P-0051), 0x344196 (P-0054), 0x56b69 (P-0059).
`0x5707b8c` and `0xabfe1b` (B3/B4 + D4a fresh-region variant), `0x14a6390` (C2): closed behind
gates that are now PRODUCTION defaults; the old paths remain reproducible with -NoReservedOk /
-NoReserveCommit / -NoAlloc2NoPoison / -NoDepthUavXlat / -NoHeapFallback.

## Reproduction (MEASURED best stack == bounded_run.ps1 defaults)
Run: `tools/scratch/bounded_run.ps1 -Tag <id>` (one launch, preflight >= 12 GiB, 60 s hard kill,
10 s cooldown; the launcher's own timeout is 55 s so the B0 thread dump fires before the kill). It writes `mode.txt`, `launcher.out.txt`, `launcher.err.txt` and one `summary.txt` line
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
    # C3: proven contract fixes, now production defaults
    RTC_SLOT85_RESERVED_OK=1 RTC_SLOT85_RESERVE_COMMIT=1 RTC_ALLOC2_NO_POISON=1
    # C5: 0x14a6390 closed 5/5 ON vs 4/5 OFF; -NoDepthUavXlat reproduces the old wall
    RTC_SLOT85_DEPTH_UAV_XLAT=1
    # D4a: fresh-region heap-open failure -> committed texture (5/5 ON vs 3/5 OFF).
    RTC_SLOT85_HEAP_FALLBACK=1
    # console-only assert skips (ABI translation, logged on every hit as `VEH skip console assert`):
    RTC_DESC_HEAP_SKIP_ASSERT=1 RTC_SPAN_SKIP_ASSERT=1
    # DIAG-cold (fire only on fault/init, no per-call hot trace):
    RTC_DIAG_CPP_THROW=1 RTC_DIAG_ROOT_SIG=1 RTC_DIAG_FAULT_CTX=1 RTC_DIAG_PAGE_LEDGER=1
    RTC_DIAG_BREAKCTX=1
    # explicitly OFF by the runner (no stale inheritance): RTC_XG_TILING_EXACT, RTC_XMEM_SCATTER_LOCK,
    # RTC_DIAG_SCATTER_RACE, RTC_DIAG_CREATE_LOG, RTC_POOL_COMMIT, RTC_APU_SKIP_ASSERT,
    # RTC_DIAG_HASH_TRACE, RTC_DIAG_XG_TRACE, RTC_SLOT25_TRACE, RTC_DIAG_PSO_CREATE, RTC_VT_AUDIT,
    # RTC_DIAG_APU_ONESHOT, RTC_DIAG_VERIFY_CTX (G2 cold DR; enable only with -DiagVerifyCtx),
    # RTC_FENCE_MIRROR_MONOTONIC (G3 gate; enable only with -FenceMonotonic until promoted),
    # RTC_DIAG_DEV_WATCH (H2 cold watchdog; enable only with -DiagDevWatch),
    # RTC_DIAG_PC_RING (J1 atomics-only PC-call ring; enable only with -DiagPcRing)
A/B controls: -LegacyXg -NoMixed -NoAllocExact -NoCmdList -NoBridge -Frames N -Audit -Oneshot
-Slot25Trace -DiagPsoCreate -DiagPsoThread -NoReservedOk -NoReserveCommit -NoAlloc2NoPoison
-NoSwizzle -NoDepthUavXlat -NoHeapFallback -DiagDrainCtx -DiagFenceTrace -DiagVerifyCtx
-FenceMonotonic -DiagDevWatch -DiagPcRing -DebugLayer -InfoQ -NoComputePso (DIAG/A-B; no fix based on them).
    # -InfoQ = debug layer mode 2 (breaks cleared) + continuous info-queue drain in -DiagDevWatch.
    # -NoComputePso = I2 A/B control: RTC_DEV_COMPUTE_PSO=0 (never reaches firsttick).
Logs: %LOCALAPPDATA%/rtc/logs (substitute.log) and %TEMP%/rtc-typed-<pid>.log.
RULE: this stack and bounded_run.ps1 defaults change only together, in one commit.

## Per-run regression guards (bounded_run reports all of them)
0x1d52fa1=0, 0x555e3b1=0, 0xf2cc4b=0, 0x6eb888=0, 0x51fbd71=0, 0x344196=0, 0x56b69=0, sentinel=0,
PAGENUM unaligned=0, placed>=9, committed 30/30, skipassert logged (console-only). `0x5707b8c`,
`0xabfe1b`, `0x34c0bd`, `0x14a6390` and `0x2474606` are counted separately: wall family, not guards.

## Next
1. W-fatal `IMG+0x2474606`: F1/F2/G1/G2 named and cold-captured the fence-mirror branch A
   (`rdx=-1 [rdi]=-1`); G3's clamp removed that branch and exposed `ID3D12Resource::Map` returning
   `DEVICE_REMOVED`. H1 measured the REAL reason at the wall as `DXGI_ERROR_INVALID_CALL
   (0x887A0001)` and named `IMG+0xba37b1` as PC `ID3D12Resource::Map` (slot 8) — a reporter, not the
   root. The next measurement is H2: a cold device-loss watchdog plus GPU-submit ring to name the
   invalid call that occurred BEFORE the loss. H2 measured the transition (`DEVLOST
   reason=0x887a0001`) and the ring (SUBST before firsttick, FALLBACK ~10 s before loss, no EXEC
   on our wrapper), but did NOT causally name VA-mismatch vs substitute-PSO. I1/I2 then named real
   invalid CPU calls by info-queue TEXT but lost the `DEVLOST` endpoint under the debug layer;
   `-NoSwizzle` still lost the device and `-NoComputePso` skipped the phase. The next measurement
   must observe the offending call WITHOUT moving the endpoint — e.g. a per-call slot/args ring
   dumped at `DEVLOST` on the production stack, or a local PC probe of the named create desc.
   J1 delivered that ring: it shows no invalid forwarded PC call before the loss, so the next
   measurement is J2 — a SAFE logging wrapper for direct resource/heap calls (full console
   inline-state region; no simple PC submit for 0x23). No H3 gate until then; the clamp stays
   default OFF.
2. Repeat the D1/D3 cycle for whichever endpoint the promoted stack reproduces. A run with no fatal
   after firsttick and `survival_ms >= 2000` is a PASS-candidate; confirm 5/5 before tagging.
3. Then E2: present hook, `F` line, p50/p95/p99.

## Risks (top)
- F2/F3/G2 debt: PC `GetCompletedValue` on the title's shared fences returns `u64::MAX` in-game while
  a fresh local PC fence returns 0/7 (MEASURED `fence_probe`). G2 proved the mirror really was `-1`
  at the comparison; the stale PC fence object that feeds it is still not identified. F3's partial
  sentinel suppression did NOT close the wall and that gate was deleted; do not resurrect it as a
  fix without a new A/B verdict. G3's stronger monotonic clamp removes branch A but exposes
  `DXGI_ERROR_DEVICE_REMOVED` at `IMG+0x4e9b68d`; that HRESULT's source is UNKNOWN and the gate
  is unpromoted.
- Refuted D4b gate: plain PC `ExecuteCommandLists` for console `ExecuteCommandLists2X` drops the
  frame-pipeline token and the `NO_SWITCH_BUFFER`/`CHAIN_SEGMENTS` flags; 3/3 clean ON runs revived
  `IMG+0x1d52fa1` and only 3 resources were placed. Do not resurrect it as a "cheap fix".
- D4a debt: a committed fallback resource has a DIFFERENT GPU VA than the console ResourceLocation.
  It is enough for E1k create/survival, not for a finished frame; full VA mapping is P1b/E2 work.
  Only ON runs that actually meet a fresh reserved region exercise the branch (1/5 in the A/B set).
- `RTC_SLOT85_RESERVE_COMMIT` commits a 64 KiB window per reserved placement; there is no honest
  eviction hook, so the windows are COUNTED (`reserve_windows=N` in summary) and released only when
  the process exits. Revisit before E5.
- CPU reached 90 C and the machine rebooted during `c2-on5` (owner report + Kernel-Power 41 at
  12:17:54). Temperature sensors are not exposed here (WMI/counters return no data); only read-only
  load/commit checks, cooldown and one launch at a time are used. No hardware setting was changed.
  A previous session's last ON launch and this session's first OFF launch overlapped ~10 s at
  startup; the runner's stale-process preflight passed for every counted run, and all later launches
  were strictly serial (docs/evidence/d4a/summary.md).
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
