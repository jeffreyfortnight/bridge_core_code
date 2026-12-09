# FLAGS — bridge_core_2 (registry; keep in sync with code; linted by tools/flag_lint.py)

Classes: `PROD` (in the production stack), `AB` (opt-in gate, default OFF), `DIAG-cold` (fires only on
a fault/init), `DIAG-hot` (per-call; NEVER in the production stack), `INFRA` (service/compile-time).
A flag exists only if the code reads it; a script that sets an unknown flag is a lint failure.
Defaults live in the code; the production values live in `tools/scratch/bounded_run.ps1` and in
`docs/STATUS.md` "Reproduction" (they change only together).

## Production stack (ON in bounded_run defaults)
| Flag | Value | Role |
|---|---|---|
| RTC_FRAMEPACE_X | 1 | console frame clock (slot 80 WaitFrameEventX) |
| RTC_GFX_DEVICE | real | real PC device creation |
| RTC_GFX_VM | precedent | ConfigureVirtualMemory translation |
| RTC_CRED_FACTORY | object | DStorage factory object (cred_x module) |
| RTC_DEV_SLOT85_IMPL | 1 | slot 133 `CreatePlacedResourceX1` implementation |
| RTC_SLOT85_HEAP | section | heap over section |
| RTC_SLOT85_LAYOUT | swizzle | layout translation |
| RTC_SLOT85_MSAA | committed | unplaceable textures -> committed pool (P-0032) |
| RTC_PHYS_MAP_ALIGN | reservation | physical map alignment |
| RTC_DEV_ALLOC2 | 1 | alloc2 path |
| RTC_DESC_HEAP_ABI | 1 | descriptor-heap ABI (slots 9/10 out-param, P-0028) |
| RTC_DESC_HEAP_SKIP_ASSERT | 1 | skip console-only handle-base assert IMG+0x1cf336c (logged every hit) |
| RTC_SLOT25_ARGS | 1 | GetResourceAllocationInfo args |
| RTC_DEV_COMMITTED3 | 1 | committed resource path |
| RTC_SPAN_SKIP_ASSERT | 1 | skip console-only 2 MiB span check IMG+0x247af2d (logged every hit) |
| RTC_MARK_SKIP_ASSERT | 1 (`2` = J9f experiment) | J9f: skip console-only marker-check assert IMG+0x131a2ad (checker false -> int3; mode 1 fallthrough is the node-mark success path, mode 2 returns without marking; logged every hit) |
| RTC_ALLOC_SKIP_ASSERT | 1 | J9h: skip chunk-allocator assert IMG+0x2474680 (allocator NULL -> int3; fallthrough is the normal return, rax ignored by caller; logged every hit) |
| RTC_DEV_COMPUTE_PSO | 1 | compute PSO path |
| RTC_DEV_COMPUTE_PSO_SUBSTITUTE | 0x9568 | RT-only substitute (garbage if dispatched; DIAG-grade risk) |
| RTC_DEV_CMDSIG_XLAT | 1 | command signature translation |
| RTC_DEV_PAGE_POOL | 1 | page pool |
| RTC_DEV_SAMPLER_UNBOUNDED | 1 | unbounded sampler |
| RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE | 1 | forward root-sig serialize to PC |
| RTC_DEV_CBV_RAW | 1 | raw CBV |
| RTC_MAP_PLACEHOLDER | late | placeholder mapping |
| RTC_APU | 2 | DIAG silent-audio bridge (no decode; P3 replaces) |
| RTC_APU_XAPU_PIPELINE | 1 | XApu command->result pipeline |
| RTC_APU_ACP_XAPU_BRIDGE | 1 | ACP->XApu result linkage |
| RTC_APU_BRIDGE_FRAMES | 960 | bridge write size (0 = write nothing) |
| RTC_APU_BRIDGE_CHANNELS | 1 (default) | channel count of the synthetic result tail |
| RTC_SLOT85_HEAP_CACHE | 1 | one PC heap per allocation base (P-0039/42); J9g: section heaps also reused per section (per-call opens exhausted the driver at 125 on one section -> E_OUTOFMEMORY on every marker-phase slot-133 call) |
| RTC_XG_COMPUTER | full | 14-slot XG computer, header-correct (P-0051 fix) |
| RTC_XMEM_SCATTER_MIXED | 1 | mixed page arrays per-element (P-0051 fix) |
| RTC_ALLOC_INFO_FORMAT_EXACT | 1 | factual format bytes 113/114/116..120/189..191 (P-0054 fix) |
| RTC_DEV_CMDLIST_LAYOUT | 1 | console-shaped List object (P-0059 fix) |
| RTC_SLOT85_RESERVED_OK | 1 | C3: slot 133 accepts a VA in a MEM_RESERVE region (B3/B4 closed 5/5; -NoReservedOk is the A/B control) |
| RTC_SLOT85_RESERVE_COMMIT | 1 | C3: commit one 64 KiB window at a reserved placement VA (-NoReserveCommit is the A/B control) |
| RTC_ALLOC2_NO_POISON | 1 | C3: slot 108 never forwards a poisoned allocation info (-NoAlloc2NoPoison is the A/B control) |
| RTC_SLOT85_DEPTH_UAV_XLAT | 1 | C2/C5: drop UAV on DS resources and legalize DS committed state 0x8 -> 0x10 (closed 5/5; -NoDepthUavXlat reproduces IMG+0x14a6390) |
| RTC_SLOT85_HEAP_FALLBACK | 1 | D4a: textures only — a failed heap open creates a committed PC resource instead of returning E_INVALIDARG (5/5 ON, 3/5 OFF reproduces `IMG+0x5707b8c`; -NoHeapFallback is the A/B control) |
| RTC_DEV_CLEAR_RETRY | 1 (default; `0` = A/B kill-switch) | J6: committed creates retry once without OptimizedClearValue after E_INVALIDARG (PC rejects many console clears — probe `tools/scratch/ds2048_probe.rs`); only fires on currently-failing paths |
| RTC_DEV_DEPTH_SRV | 1 (default; `0` = verbatim A/B control) | J9h: depth-format SRVs (40,45,55,118,119,120,121,39,19,44) rewritten to R32_FLOAT on 32-bit depth resources (39/40) and not forwarded otherwise (incl. null-resource) — offline probes measure instant device removal for forwarded depth SRVs on this NVIDIA driver |
| RTC_DEV_UAV_ARGS | 1 (default; `0` = A/B kill-switch) | J8: slot 19 UAV creation is NOT forwarded to PC (console arg order differs: counterResource-before-desc, GDKX `d3d12_xs.h`; even order-corrected forwarding crashes init via descriptor readback) — MEASURED device-loss cause `0x887A0001` (skip-UAV A/B 2/2, wall gone). Descriptors stay title-zeroed until P1b staging; `0` restores verbatim forwarding |

## DIAG-cold (ON in the stack; fire only on fault/init; no per-call hot trace)
| Flag | Value | Role |
|---|---|---|
| RTC_DIAG_CPP_THROW | 1 | decode 0xE06D7363 throws at the fault (light path since J9: obj_plus8 store + counter only, no backtrace/allocs during dispatch) |
| RTC_DIAG_CPP_THROW_FULL | 0 | J9: full throw trace (backtrace + module queries + bt lines) for offline `tools/throw_report.py` runs; default OFF (heavy work during C++ unwinding is reentrancy-prone) |
| RTC_DIAG_ROOT_SIG | 1 | log root-sig creates (infrequent) |
| RTC_DIAG_FAULT_CTX | 1 | one-shot fault context dump |
| RTC_DIAG_PAGE_LEDGER | 1 | static page-array ring; dump only on fault |
| RTC_DIAG_BREAKCTX | 1 | context at int3 |
| RTC_DIAG_DRAIN_CTX | 0 | E2/E3/F2: cold read-only dump of the title's deferred-release ring/bucket + our release ring at `IMG+0x2474606`; DIAG-cold but default OFF, armed only by -DiagDrainCtx |
| RTC_DIAG_FENCE_TRACE | 0 | F2: log only a `u64::MAX` write into a fence mirror (poller or signal); DIAG-cold, default OFF (-DiagFenceTrace) |
| RTC_DIAG_VERIFY_CTX | 0 | G2: ONE cold exec DR0 at `IMG+0x4fb0e24`, armed only from the verifier call to our fence wrapper; captures `rdx`/`rdi`/`[rdi]` before the abort reporter. Default OFF (-DiagVerifyCtx) |
| RTC_DIAG_DEV_WATCH | 0 | H2/I1: one 200 ms cold poller logs the first PC device-loss transition with the last 16 GPU events (EXEC/SIG/WAIT/FALLBACK/SUBST). With `RTC_D3D12_DEBUG=2` it also drains the PC info queue and logs `INFOQ sev<=1` text before `DEVLOST`. Default OFF (-DiagDevWatch) |
| RTC_DIAG_DRED | 0 | J5: force-enable DRED auto-breadcrumbs + page-fault reporting on the real PC device; cold dump (`DRED crumbs`/`DRED pagefault` via trace_try) at the DEVLOST transition. Pair with -DiagDevWatch. Default OFF (-DiagDred) |
| RTC_OBJ_FREE | 0 | S10 A/B: free ObjWrap/ListObj/HeapWrap boxes on final Release (leak fix under test; fence mirror box never freed). Default OFF (-ObjFree) |
| RTC_DIAG_MEMSET_GUARD | 1 (default; `0` = A/B kill-switch) | J9: VEH skips VCRUNTIME memset-to-null calls from the title image (dst global null); narrow gates (write-to-null + VCRUNTIME140 + return into title image) |
| RTC_DEV_BURST_COMMIT | 0 | J9h A/B: redirect slot-133 placements with call number > RTC_DEV_BURST_FROM (default 3900) to committed creates. Tests the deterministic 642-call burst ending ~0.62 s before every flip. Default OFF (-BurstCommit) |
| RTC_DEV_ALL_COMMITTED | 0 | J9h decisive A/B: every slot-133 placement committed, zero heap opens. Tests external H1/H3 (section-heap finalization / scatter-under-heap). Default OFF (-AllCommitted) |
| RTC_DEV_PSO_SUBST_ALL | 0 | J9h A/B: substitute every compute PSO with the last compiled blob for the same root (mismatch forwards original). Tests deferred shader-compile validation. Default OFF (-PsoSubstAll) |
| RTC_DEV_PSO_SKIP | 0 | J9h A/B: fail compute-PSO creates without forwarding (2742/run). Tests PSO/root-sig deferred validation as latch source. Default OFF (-PsoSkip) |
| RTC_DEV_SIG_CLAMP | 0 | J9h A/B: forward Signal values clamped to the fence mirror max (no PC-side regressions). Default OFF (-SigClamp) |
| RTC_DEV_CMDSIG_SKIP | 0 | J9h A/B: fail CreateCommandSignature without forwarding. Tests translated cmdsig descs as deferred-latch source. Default OFF (-NoCmdSig) |
| RTC_DIAG_HRDR4 | 0 | J9h DIAG: DR0 on D3D12Core CreateCommandQueue impl (any device object); ring of this+caller, per-thread budget 64. Default OFF (-DiagHrDr4) |
| RTC_DIAG_QCREATE_SINK_AFTER | -1 (off) | J9h DIAG: in the real-device CreateCommandQueue trampoline, fail creates after N with E_FAIL without forwarding. Sync-point vs timer latch discriminator. Default OFF (-DiagQCreateSink = 6) |
| RTC_DIAG_HRDR3 | 0 | J9h DIAG: cold DR0 on d3d12.dll!D3D12CreateDevice; logs every in-process device creation (adapter, caller). Default OFF (-DiagHrDr3) |
| RTC_DIAG_HRDR2 | 0 | J9h DIAG: cold DR0 at IMG+0xba37b1 (checkpoint queue-create call); logs object/vtable/slot8-fn module. Default OFF (-DiagHrDr2) |
| RTC_DIAG_HRDR | 0 | J9h DIAG: DR0 on title HR-check wrapper IMG+0x4e9b660 (all threads); atomics ring of (hr, caller) dumped at DEVLOST. Names the failing checked call. Default OFF (-DiagHrDr) |
| RTC_DIAG_WARP | 0 | J9h DIAG: create real device on WARP software adapter (EnumWarpAdapter). NVIDIA-vs-runtime differential for the deferred INVALID_CALL latch. Default OFF (-DiagWarp) |
| RTC_DIAG_REALDEV_HOOK | 0 | J9h DIAG: vtable-clone hook on the REAL device (slots 7/8) and real-device-created queues (slots 10/14/15), plus phys_map scatter notes (kinds 6-9); atomics ring dumped at DEVLOST. Names out-of-wrapper channels around the flip. Default OFF (-DiagRealDevHook) |
| RTC_DIAG_FLIP_THREADS | 0 | J9h DIAG: at the DEVLOST flip, suspend all threads and dump RIP (module+RVA) + in-module stack qwords. One-shot cold. Default OFF (-DiagFlipThreads) |
| RTC_DIAG_WATCHDOG_QUIT | 0 | J9h DIAG: worker sets title watchdog quit byte (IMG+0x71b6340) every 500 ms (larp pattern) so a stalled title hangs to the launcher dump instead of dying at 30 s. Diagnostic only, never a fix. Default OFF (-DiagWatchdogQuit) |
| RTC_DIAG_SIG_NOFWD | 0 | J9h DIAG: do not forward fence Signals to PC (note_signal still recorded). Tests Signal forwarding as the deferred-removal trigger (SIG burst ends ~2.9 s before every flip). Default OFF (-DiagSigNoFwd) |
| RTC_DIAG_GETDEV_LOG | 0 | J9h DIAG: log-only GetDevice (slot 7) on wrapped children (objwrap kinds + reswrap resources/heaps), capped at 64 lines. Detects real-device acquisition bypass. Default OFF (-DiagGetDevLog) |
| RTC_DIAG_MARK_DR | 0 | J9g: one-shot DR0 on the marker thread at checker-A epilogue IMG+0x193e2d4; dumps target object/vtable module then HRESULT (MARKDR lines). DIAG-cold, default OFF (-DiagMarkDr) |
| RTC_DEV_VIEW_SKIP | 0 | J9g A/B: do not forward slot 20/21 (RTV/DSV) creates to PC (UAV-skip precedent, J8). Discriminator for the post-J9g 0x887A0001 wall. Default OFF (-ViewSkip) |
| RTC_DEV_NULLSRV_SKIP | 0 | J9g A/B: do not forward null-resource SRV creates (slot 18 override; skipped call leaves a zero descriptor = PC null SRV). REFUTED as the J9g remover (nsrv1: same wall/timing). Default OFF (-NullSrvSkip) |
| RTC_DEV_BUFSRV0_SKIP | 0 | J9h A/B: do not forward BUFFER SRVs with NumElements==0 (all VIEWANOM SRV hits share NumElements=0 on UNKNOWN-format buffers). REFUTED as remover (buf0-1/2 same wall). Default OFF (-BufSrv0Skip) |
| RTC_DEV_PLACED_CLEAR_DROP | 0 | J9h A/B: pass no OptimizedClearValue to PC placed creates (slot 133). REFUTED as remover (clr1/2 same wall). Default OFF (-PlacedClearDrop) |
| RTC_DEV_COMMIT_LAYOUT_UNKNOWN | 0 | J9h A/B: strip texture layout to UNKNOWN in committed-fallback creates (both paths). Tests kept console swizzle layout as the post-J9g 0x887A0001 source. Default OFF (-CommitLayoutUnknown) |
| RTC_DEV_TEX_ALIGN | 0 | J9h A/B: round texture placement heap offsets up to their allocation alignment (buffers already round to 64 KiB). Tests misaligned-placement deferred removal. Default OFF (-TexAlign) |
| RTC_DEV_MARK133_SKIP | 0 | J9h A/B: redirect slot-133 placements whose caller is checker-A epilogue (return IMG+0x193e2db, count>4000) to the committed path instead of the section heap. Discriminator for placements as the post-J9g 0x887A0001 source. Default OFF (-Mark133Skip) |
| RTC_COMMIT_TRACE | 0 | P-0037: launcher-only, after the target has exited — samples free commit at +8/+30/+120 s to separate the kernel-teardown artifact from real drift. No per-call cost; default OFF |

## A/B gates (default OFF; the old path stays reproducible)
| Flag | Values | Role |
|---|---|---|
| RTC_XG_COMPUTER | full / tiling / legacy | A/B: header-correct 14-slot table vs the P-0045 tiling table vs the 9-slot object |
| RTC_XG_TILING_EXACT | 1 | P-0048 exact tiling (superseded by full) |
| RTC_XMEM_SCATTER_LOCK | 1 | P-0049 batch lock (no causal fix claimed) |
| RTC_POOL_COMMIT | demand | demand commit (not viable yet, IMG+0x19f4f58) |
| RTC_APU_ACP_XAPU_BRIDGE | 0 | baseline without the ACP->XApu linkage (-NoBridge) |
| RTC_DEV_CMDLIST_LAYOUT | 0 | old 0x38-byte wrapper (-NoCmdList) |
| RTC_SLOT85_RESERVED_OK | 0 | A/B control -NoReservedOk: old refusal of a MEM_RESERVE VA |
| RTC_SLOT85_RESERVE_COMMIT | 0 | A/B control -NoReserveCommit: no 64 KiB window before the PC heap open |
| RTC_ALLOC2_NO_POISON | 0 | A/B control -NoAlloc2NoPoison: forward the poisoned allocation info verbatim |
| RTC_SLOT85_HEAP_FALLBACK | 0 | A/B control -NoHeapFallback: early E_INVALIDARG on a failed heap open (larp heaps precedent for the ON path) |
| RTC_FENCE_MIRROR_MONOTONIC | 1 (default; `0` = A/B kill-switch) | G3/S4: every fence-mirror write rejects `u64::MAX` and any regression; the console fence has no `-1` state. Promoted to prod default 2026-12-09 (G3: branch-A hits -> 0); `-NoFenceMonotonic` reproduces the verbatim path |
| RTC_DEV_COMPUTE_PSO | 0 | I2 A/B control (-NoComputePso): no substitute compute-PSO translation; MEASURED to stop before firsttick, so not a valid OFF control for the device-loss phase |

## DIAG-hot / one-shot (default OFF; NEVER in the production stack)
RTC_DIAG_PC_RING (J1: atomics-only 1024-entry PC-call ring, dumped once at DEVLOST/wall;
    default OFF, -DiagPcRing; NEVER in the production stack),
RTC_DIAG_RES_WRAP (J2: wraps ID3D12Resource/ID3D12Heap out-params so direct title calls are
    visible; every forward writes the return into a 256-entry atomics ring (RESFR), a text log
    only on an HRESULT failure or a broken canary; default OFF, -DiagResWrap; NEVER in the
    production stack. Classified DIAG-hot here because every forward does a per-call atomic store
    (J1 ring is the precedent), even though its text sink is cold. Console slots per gdkx
    d3d12_xs.h: 8 Map, 10 GetDesc, 12 Write, 13 Read, 14 GetHeapProperties, 15 GetPlacementDescX,
    17 SetValidationFlagsX),
RTC_DIAG_SCATTER_RACE, RTC_DIAG_CREATE_LOG, RTC_DIAG_PSO_CREATE,
RTC_DIAG_PSO_THREAD,
RTC_DIAG_CRED_TRACE, RTC_DIAG_APU_ONESHOT, RTC_APU_SKIP_ASSERT, RTC_SLOT25_TRACE,
RTC_DEV_ALLOC2_TRACE, RTC_DEV_LIST_TRACE, RTC_DEV_CMDSIG_DUMP, RTC_DEV_COMPUTE_PSO_DUMP,
RTC_DEV_COMPUTE_PSO_MEM, RTC_PSO_DUMP, RTC_ROOT_SIG_DUMP, RTC_ACP_TRACE, RTC_SLOT85_DIAG,
RTC_D3D12_DEBUG (1 = validation, 2 = breaks cleared + I1 info-queue drain with -DiagDevWatch),
RTC_D3D12_GBV, RTC_PHYS_MAP_RUNS, RTC_PROBE_PROT, RTC_VT_AUDIT,
RTC_DIAG_ALLOC_TABLE.
`RTC_DIAG_TRACE` gates the per-call typed trace (`typed_common::trace`), devwrap `emit`/`subst_log`
and the runtime `WriteFile` tracing; default OFF in the production stack (`-DiagTrace` in
bounded_run for evidence runs). Cold paths stay always-on via `trace_try` (VEH/UEF/CPPTHROW,
DEVLOST dumps, E1K firsttick, PAGENUM census, page-ledger dumps).
REMOVED A2 (dead): RTC_DXIL_DUMP, RTC_DEV_COMPUTE_PSO_CORRUPT, RTC_DEV_COMPUTE_PSO_CORRUPT_TAIL,
RTC_DEV_COMPUTE_PSO_SKIP, RTC_DESC_HEAP_CONSOLE, RTC_DEV_SLOT15_FWD. One more flag was removed as
dead because no code ever read it (a texture-computer selector that the old repro scripts assigned and
the old repro stack documented); its exact name is recorded in the A5 audit commit message, not
repeated here, so that a grep for live flags stays clean.

## INFRA / compile-time (whitelisted by flag_lint)
RTC_PROXY_MODULE, RTC_PROXY_ALIAS, RTC_CONFIG, RTC_PROXY_DIR, RTC_PROXY_TRACE_DIR,
RTC_PROXY_FWD_(prefix), RTC_PROXY_RET_(prefix), RTC_PROXY_FWD_DUMP, RTC_RUN_TIMEOUT_S,
RTC_PREFLIGHT_COMMIT_MB, RTC_LAYER_UEF, RTC_DIAG_VEH, RTC_DIAG_UEF, RTC_DIAG_VEH_BYTES,
RTC_TYPED_TRACE, RTC_XMEM_64K, RTC_XMEM_FLAGS, RTC_XMEM_PHYS, RTC_DIAG_POLL_MS,
RTC_DIAG_SKIPVIEWS.
