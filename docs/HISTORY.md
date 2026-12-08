# HISTORY — one line per closed wall

Format: `P-xxxx: wall -> cause -> fix — measured: <command> -> <artifact>`.

P-0000: flat snapshot would not build -> files flattened, no crate layout -> reconstructed rtc/ + proxy/
  workspaces (75 files) — measured: tools/verify.ps1 -> ALL PASS (rtc 6/6, proxy 300/300, check OK).

Walls from the pre-reconstruction snapshot (the old `bridge_core` mirror, which used its own
P-numbering) are REPORTED, not re-measured here; each one is re-verified as it is touched. The
P-numbers below P-0027 belong to that snapshot and do not address this repository's code.

Infra steps of the A-series audit (not closed walls, recorded so the numbering stays legible):
A1: E1k made measurable (t_ms on firsttick/VEH/UEF, launcher T0 + TARGET exit_code, runner
  mode/exit/guards/survival_ms, .gitignore negation for evidence logs) — measured: verify ALL PASS;
  bounded a1-sanity2 -> wall IMG+0x5707b8c, guards 0, survival_ms=13687.
A2: superseded DXIL capture (ReadFile hook + inflate scan) and dead A/B flags removed — measured:
  verify ALL PASS; bounded a2-sanity -> same wall, same placed/committed.
A3: dead files removed (stale brief, cfg_diff/redact, 4 legacy repro scripts, 5 one-shot probes) —
  measured: verify ALL PASS, no dangling references in live documents.
A4: device table parsed to 139 slots; slot 0x85 named `CreatePlacedResourceX1`, 87
  `OpenExistingHeapFromAddress`, 0x56 `CreatePipelineState` — measured: table_map --check 0x85;
  verify ALL PASS; the bounded endpoint moved to IMG+0xabfe1b with all guards 0 (STATUS.md).

P-0027: rip=0 at d3d12_xs.dll+0x33080 (NULL descriptor-heap real vtable slot) -> heap_get_gpu_handle
  forwards to real slot 12 which is NULL -> guard the heap handle getters (NULLSLOT log + 0, not AV) +
  vt_audit (default OFF) + /MAP symbolizer — measured: tools/resolve_rva.py ... 0x33080 ->
  heapwrap::heap_get_gpu_handle+0x10; tools/verify.ps1 -> ALL PASS; repro (the then-current repro
  script, removed in A3; bounded_run.ps1 supersedes it) ->
  0x6eb888 stays gone, new wall IMG+0x555e3b1 (write 0x1, System Init).

P-0028: IMG+0x555e3b1 write 0x1 (System Init) -> heap CPU/GPU handle getters forwarded to WRONG real
  slots (11/12; real PC ID3D12DescriptorHeap has 12 slots: 9=GetCPU,10=GetGPU, both via rdx out-param)
  -> returned 0x1 -> title wrote descriptor through it. Fix: forward to real slots 9/10 and pass
  rdx=&out; add null_ring + CFG dump + REALTYPE + VEH WRITE_SMALL. measured: heap GetCPU->0x267d5350000,
  GetGPU->0x5678a01000000 (valid), 555e3b1 gone, rip=0 gone, reaches Game Init Frame 0 (exit 0x80000003);
  tools/verify.ps1 -> ALL PASS. 0x6eb888 now surfaces as worker audio assert (next layer, P3).

P-0029: audio worker assert (0x1d52fa1/0x6eb888) -> worker spins on XApuGetResultCount=0 (no decode
  result) -> assert. Calibrated heap ABI standalone (tools/scratch/heap_abi_probe.rs): vt_len=12
  owner=D3D12Core.dll, GetCPU=9/GetGPU=10 via rdx out-param (P-0028 fix confirmed). Added ACP
  blackbox (A1) + unmapped-token ring (A2). Dry XApu result (default OFF) moved wall to rip=0 (zeroed
  result not a valid object) -> real fix needs title XApu result-format RE (multi-session). measured:
  heap_abi_probe vt_len=12; typed log XApuGetResultCount->0 spin; tools/verify.ps1 -> ALL PASS.

P-0030: XApu command->result pipeline (mf_x__xapu.h) implemented in typed_xapu.rs (default OFF
  RTC_APU_XAPU_PIPELINE) with layout tests. But MEASURED: title calls ONLY XApuConnect+XApuGetResultCount,
  NEVER XApuEnqueueCommand (submits via AcpHal::SubmitCommand type=2 notif=0) -> so enqueue-E_NOTIMPL
  is NOT the blocker; real gap = AcpHal->XApu result linkage (cross-DLL decode server). measured:
  typed log XApuEnqueue count=0, GetResultCount=0 x197; audio_x 31 tests; tools/verify.ps1 -> ALL PASS.
P-0031: XApuGetResultCount=0 (P-0030 gap) -> cross-DLL ACP->XApu bridge: apu_x finds an audio_x export
  by toolhelp scan, AcpHal::SubmitCommand owes one result, XApuConnect flushes the debt and allocates a
  PRIVATE 64 KiB tail past the title's baseData where the synthetic result pointers live. MEASURED: the
  title now really dequeues (161-163 results/run, non-zero pointers inside the tail, = 3.2 s of 48 kHz
  audio), no
  write ever leaves the tail (frames=0 writes nothing). The 0x80000003 wall at IMG+0x1d52fa1 is unchanged
  and fires on a DIFFERENT thread than the poller, with an empty OR full queue -> the "worker spins on the
  result count" model is FALSIFIED; the assert is a thread-local one-shot init re-entry guard
  (TLS +0x1440 flag / +0x1438 owner tid), entered from IMG+0x1d52ec0 via IMG+0x5b1b738. measured:
  BRIDGE owe tid=+1 -> flush queue=1; bridge OFF = 165 zero-count polls, 0 dequeue; tools/verify.ps1 ->
  ALL PASS (docs/evidence/p-0031/).

P-0032: audio one-shot init re-entry assert (IMG+0x1d52fa1, 6 events/run) -> our slot 0x85
  CreatePlacedResourceX passed the title's console initial state 0x3/0x6 to PC CreatePlacedResource,
  which returns E_INVALIDARG for 30/30 textures (buffers and every COMMON create succeed); the init
  took that as a failed attempt and left the latch set -> create ALWAYS in COMMON, send every
  unplaceable texture to the committed pool (state_for_layout, RTC_SLOT85_MSAA=committed), and add a
  per-thread latch reader + C++ throw type decoding (?AV_com_error@@) + RTC_DIAG_APU_ONESHOT (default
  OFF). measured: 1d52fa1 6 -> 0 events across 5 runs (pids 37040/12852/36484/36924/37400), 0x6eb888
  absent, slot 0x85 30/30 committed hr=0x0, no skip-assert, image unpatched; new wall = 0xf2cc4b (zero
  page array) / 0xC0000005 memset 0x217800; tools/verify.ps1 -> ALL PASS (docs/evidence/p-0032/).

P-0033: no wall closed — offline phase for W1/W2 (page-number invariant, ABI audit, fault context,
  page ledger, commit preflight). measured: PAGENUM unaligned=0 over_ceiling=0 zero_issued=0
  (issued_total=114096); DStorage request 0x48 and D3D12_RESOURCE_DESC 56 match field for field and
  are locked with offset_of asserts; free commit is consumed by a run and not returned
  (docs/evidence/p-0033/commit.csv); tools/verify.ps1 -> ALL PASS.

P-0034: IMG+0xf2cc4b (the title asserts after XMemMapPhysicalPagesScatter returns FALSE) -> our own
  placeholder bookkeeping: a zero-page "clear" unmapped with UnmapViewOfFile and left the page
  MEM_FREE (split=0, vq_state=0x10000), and the last page of a large placeholder cannot be split
  (vq_state=0x2000) -> release with VirtualFree(MEM_RELEASE|MEM_PRESERVE_PLACEHOLDER) so the
  placeholder returns, rebuild a one-page placeholder when the split is refused, log the failing
  step and roll the batch back. measured: 0xf2cc4b 6 -> 0 events in 5/5 runs (pids
  5296/24112/7432/19584/24524), 11/11 scatters ret=1, 0 SCATTERFAIL, 1d52fa1/555e3b1 stay 0;
  new wall = 6x IMG+0x6eb888 + garbage call 0xffffffff00000001; tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0034/).

P-0035: no wall closed — descriptor-heap diagnostics (BREAKCTX, DESCHEAP log, console ABI map).
  MEASURED: the console object is a function table (m_pFunction @0), heap slots 8/9/10 =
  GetDesc(out-param)/GetCPU/GetGPU, device 14/15 = CreateDescriptorHeap/GetDescriptorHandleIncrementSize,
  slots 0x85/0x56 lie BEYOND the 76-entry device table; the first heap carries the title's own
  placement (1245184 * 32 == 0x2600000); the title never calls GetDesc or the increment size;
  at IMG+0x6eb888 all descriptor registers are 0 and r14 = 0xffffffff00000000 (the later fatal call
  is r14+1). tools/verify.ps1 -> ALL PASS (docs/evidence/p-0035/).

P-0036: IMG+0x6eb888 (descriptor slot allocator says "no slot") -> hypothesis H1 "heap base mismatch"
  -> console heap contract behind RTC_DESC_HEAP_CONSOLE=1 (placement as the heap base, GetDesc
  writes the console desc, console increments 32/16/128). MEASURED active (heap base
  0x19c00000000) and MEASURED ineffective: 0x6eb888 6 events and the fatal 0xffffffff00000001
  unchanged in 3/3 runs -> H1 REFUTED, wall NOT closed, flag stays OFF. tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0036/).

P-0037: no wall closed — commit-leak attribution. MEASURED: the ~11 GiB a run drops comes back
  within 5 s of exit (43994 -> immediate 32856 -> +5s 43630 -> +120s 43825), so the P-0033 claim
  "held until reboot" was a sampling artifact; what remains is a ~350 MiB/run drift. Preflight
  stays as written; the wcdemand route stays a future item. tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0037/).

P-0038: no wall closed — the descriptor wall is NAMED. MEASURED: `IMG+0x6eb888` is
  `test rcx,rcx; je` (a NULL argument), not an allocator sentinel; `0xffffffff00000000` is a constant
  the title builds (the console "unbound descriptor"), `IMG+0x320090` is a leaf packer and
  `IMG+0x6eb740` a range builder with no head/cursor/limit. The NULL is the return of the create
  wrapper `IMG+0x6ebaa0`, whose create fails at device slot 0x85:
  `OpenExistingHeapFromAddress hr=0x8007000e` on call #38 after 37 calls that each opened a NEW
  multi-GB heap over the whole growing region (control probe: the shape itself is accepted; the
  accumulation is what exhausts the budget). H2-CPU/H2-REMAP/H4/H5 all refuted by measurement.
  New tooling (default OFF): `RTC_DIAG_DESCALLOC` (DR0/DR1 exec, DR2 one-shot return, DR3 write
  watch, per-thread arming + snapshots), `tools/disasm.py`, `tools/table_map.py`,
  `tools/placement_ledger.py`, `tools/scratch/addr_heap_probe.rs`. tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0038/).

P-0039: wall NOT closed — heap-budget defect on the path removed. `RTC_SLOT85_HEAP_CACHE=1`
  (default OFF): one opened heap per allocation base instead of one per placement. MEASURED 4 runs:
  opens 38 -> 2, `E_OUTOFMEMORY` 1 -> 0, the fatal `0xffffffff00000001` execute fault GONE in 3/4,
  but `0x6eb888` stays 2–3 events and the run is SHORTER (placed 7 -> 1, committed 30 -> 11), the
  assert now unhandled (`exit 0x80000003`) -> not 5/5, flag stays OFF. tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0039/).

P-0040: no wall closed — labels and gate hygiene. MEASURED: the vendored header's device table is
  83 slots (0..82); slots 0x56/0x85 are OUTSIDE it, so their old names were unproven (0x85 now logged
  as an unproven label with its measured argument shape, 0x56 UNKNOWN), and the proxy names 44..82
  from the header (unit test pins the map). Launcher waits 8 s after exit before reading free commit
  (P-0037: the pool returns in ~5 s) instead of implying a reboot. Regression 3/3 identical on the
  standard stack (`0x6eb888` = 6, guards 0, placed 7, committed 30/30, ~330 MiB/run drift).
  tools/verify.ps1 -> ALL PASS (docs/evidence/p-0040/).

P-0042: IMG+0x6eb888 CLOSED (descriptor wall). Wall -> cause -> fix: the assert was a descriptor-range
  builder handed NULL because our create returned NULL; the first burst came from our slot-0x85 heap
  open answering E_OUTOFMEMORY after 38 multi-GB heaps, and the cached-heap attempt then handed out a
  RECYCLED heap object because the per-call `release_com(heap)` dropped the cache's only reference
  (MEASURED: GetDesc under the same pointer went 0x89700000 -> 0x400000, resource flags lost
  ALLOW_CROSS_ADAPTER -> E_INVALIDARG). Fix: one AddRef per cached heap + `from_cache` guard so the
  per-call path never releases a cache-owned heap + replace releases the old entry. MEASURED 8/8 runs:
  0x6eb888 6 -> 0, placed 7 -> 9, committed 30/30, guards 0, 3 heaps per run instead of 38. The fatal
  execute 0xffffffff00000001 REMAINS and is measured to be a different wall (credential path).
  tools/verify.ps1 -> ALL PASS (docs/evidence/p-0041, p-0042).

P-0045: sentinel execute `0xffffffff00000001` CLOSED (fatal -> 0, 5/5 final runs). Wall -> cause ->
  fix: the title called slot 10 (`+0x50`) of `XGTextureAddressComputer` on our `XGCreateTextureComputer`
  object; our table had 9 slots and the title executed the out-of-bounds neighbour, not a credential
  blob (P-0044 refuted that hypothesis). Fix: gated `RTC_XG_COMPUTER=tiling` builds the 14-slot table
  from the vendored GDKX header, parses the real 2-argument descriptor, and implements
  `GetResourceTiling` with all six out-parameters written and honest failure codes. MEASURED 5/5
  consecutive runs: sentinel execute 0, `6eb888`/`1d52fa1`/`555e3b1`/`f2cc4b` 0, placed 9,
  committed 30/30, PAGENUM unaligned 0; new wall `UEF at=IMG+0x51fbd71` (int3 hash-slot trap).
  One earlier run in 10 hit `f2cc4b` (intermittent, recorded in STATUS). tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0044, p-0045).

P-0049: no wall closed — the historical intermittent scatter failures were NOT reproduced. MEASURED:
  `RTC_DIAG_SCATTER_RACE=1` logged 17 calls / 19 VA spans in each of 2 DIAG runs on several tids with
  0 cross-thread VA+time overlaps and 0 `SCATTERFAIL`; `tools/scatter_race.py --self-test` PASS.
  A/B production, 10 runs with `RTC_XMEM_SCATTER_LOCK=1` and 10 without: `0xf2cc4b` 0/20, alternate
  AV `0x25a087d` 0/20, sentinel 0/20, 11/11 scatter successes, placed 9, committed 30/30. Terminal
  wall remains `IMG+0x51fbd71`. Cause of the older 1/10 and 1/3 events is UNKNOWN; the lock is a
  gated A/B tool, default OFF, not a claimed fix. tools/verify.ps1 -> ALL PASS
  (docs/evidence/p-0049, p-0049-diag).

P-0051: `IMG+0x51fbd71` int3 CLOSED (6 -> 0, 5/5). Wall -> cause -> fix: `IMG+0x3441f0` rejects
  NumStandardMips >= 7; our `GetResourceTiling` put all 9 mips into `NumStandardMips` with
  `NumPackedMips=0` instead of the packed mip tail from `xg_xs.h` (P-0050 traced the slots and
  refuted the title's `rcx+0xc` bit as the cause). Fix: gated `RTC_XG_COMPUTER=full` (header-correct
  UINT64 stubs, filled `XG_RESOURCE_LAYOUT`, standard=1/packed=8 split, exact format bytes) plus
  `RTC_XMEM_SCATTER_MIXED=1` (mixed page arrays mapped/unmapped per element instead of `gle=87`
  at `IMG+0xf2cc4b`). MEASURED 5/5: hash 0, `f2cc4b`/`1d52fa1`/`555e3b1`/`6eb888` 0, sentinel 0,
  placed 24-63, committed 48-66, scatter `ret=1` 31-32, firsttick 1, PAGENUM unaligned 0;
  new endpoints `IMG+0x344196` (3/5) and `IMG+0x56b69` (2/5) recorded, not skipped.
  tools/verify.ps1 -> ALL PASS (docs/evidence/p-0050-diag, p-0051-fix).

P-0054: `IMG+0x344196` int3 CLOSED (7 -> 0, 5/5 bounded runs). Wall -> cause -> fix: the title
  asserts the high dword of `GetResourceAllocationInfo.SizeInBytes` is zero and alignment is
  `0x1000`; one bounded `RTC_SLOT25_TRACE=1` run measured our slot 25 returning
  `size=0xffffffffffffffff align=0` for GDKX format 118 (`D16_UNORM_S8_UINT`), which was missing
  from the base `texel_block` table. Fix: gated `RTC_ALLOC_INFO_FORMAT_EXACT=1` with factual
  GDKX bytes for formats 113/114, 116..120, 189..191; base A/B table unchanged. MEASURED 5/5:
  `0x344196` 0, `0x56b69` still 10 handled AV events/run (writer of cursor `-1` UNKNOWN),
  free commit 39.2 -> 38.7 GiB, `verify.ps1` -> ALL PASS. E1k stays OPEN
  (docs/evidence/p-0054-confirm, p-0054-fix5).

P-0059: `IMG+0x56b69` CLOSED (0 in 7/7 ON runs). Wall -> cause -> fix: the title appends 16-byte
  command records through the handle we return from `CreateCommandListX`; our 0x38-byte
  `ObjWrap` has no console inline state, so `+0x18` was our own magic. Fix: gated
  `RTC_DEV_CMDLIST_LAYOUT=1` returns the `d3d12_xs.h` List object (`m_pFunction` +0x00,
  `m_Putter` +0x18, `m_cpuState` +0x140, root packet headers +0x144/+0x344, PSO shadow +0x544,
  bookkeeping at +0x968) with `put/limits = 0`, so every command takes the out-of-line table
  (slot 14 `Dispatch` measured as a table call with args). MEASURED: `verify.ps1` ALL PASS;
  7/7 ON runs 28.8-31.7 s (old wall reproduced at 26.62 s in P-0056), guards
  `1d52fa1/555e3b1/f2cc4b/6eb888 = 0`, `PAGENUM unaligned = 0`, sentinel 0; E1k OPEN at the
  next wall `IMG+0x5707b8c` (title null-lookup assert, no proxy frame).
  (docs/evidence/p-0059/).

P-0061: slot `0x56` NAMED, proposed PSO causality REFUTED — MEASURED: trusted GDKX Device2 table gives
  slot 86 = `CreatePipelineState` (56 = Serialize, 57 = Deserialize, 60 = CreateGraphicsX); the
  base-table-only `table_map.py` label UNKNOWN was not a refutation. `IMG+0x5707b8c` is a failed
  title create (`IMG+0x34beb0`), not a hash lookup: `rsi` is the title's own global
  `IMG+0x84dcbf0`, written only by title code/initialisation, never a device out-parameter; in the
  preserved wall log the last slot-86 calls are on another thread stack. DIAG runs moved to older
  intermittent walls, so no same-run causality. No fix installed; `RTC_DIAG_PSO_CREATE` ring default
  OFF; `verify.ps1` ALL PASS (docs/evidence/p-0061/).

B0/B1/B2: two failed-create endpoints named and same-thread causality settled — MEASURED: static
  disasm `IMG+0x34beb0 -> 0x193de10 -> 133/127` + `0xabfad0 -> 108`, no PSO slot (V-B, B1);
  per-thread ring at `IMG+0xabfe1b` ends with slot `0x6c out=0xffffffffffffffff` on the wall thread
  (B2, 2/2); the post-fatal hang is now dumped (B0, `hang-30288.log`, 89 threads) with cause UNKNOWN.
  No guess-fix installed (docs/evidence/b0/, b1/, b2/, b4/).

B3: `IMG+0xabfe1b` (slot 108 PC poison `u64::MAX`) -> layer allocation model, gated
  `RTC_ALLOC2_NO_POISON` (default OFF) — MEASURED: control pid 28924 keeps the wall + guards,
  ON runs (31556/30288/9948/11648/26576) have `abfe1b=0`; new wall `IMG+0x14a6390`. Not promoted
  to the production stack (docs/evidence/b3/summary.md).

B4: `IMG+0x5707b8c` (slot 133 refused a `MEM_RESERVE` VA; then PC heap open refused `protect=0x0`)
  -> gated `RTC_SLOT85_RESERVED_OK` + one 64 KiB `RTC_SLOT85_RESERVE_COMMIT` window (default OFF)
  — MEASURED: `window_29660_5707b8c.txt` names the heap-open refusal, all ON runs have `5707b8c=0`;
  new wall `IMG+0x14a6390` (PC refuses a 3D texture desc, exact field UNKNOWN). Swizzle/flag-drop
  hypotheses refuted and deleted; E1k still OPEN (docs/evidence/b4/summary.md).

C1: local controlled PC probe named the 3D-texture invalid fields — MEASURED: `tex3d_probe.exe`
  sanity S_OK; 3D 768x768x6 R16_TYPELESS flags 0x6 fails at every state, DS-only 0x2 rejects state
  0x8 and accepts 0/0x10/0x400. Verdict DS|UAV conflict + illegal committed state (docs/evidence/c1/).

C2: `IMG+0x14a6390` -> targeted drop-UAV-on-DS plus DS state 0x8 -> 0x10, gated
  `RTC_SLOT85_DEPTH_UAV_XLAT` (default OFF) — MEASURED: ON 5/5 wall=0, OFF 4/5 reproduces it;
  4/5 early ON runs exposed a different fresh-region heap-open `0x5707b8c`, one promoted-default ON
  run reached `IMG+0x2474606` with all old guards 0. E1k still OPEN (docs/evidence/c2/summary.md).

C3: promote the proven B3 gates (`RESERVED_OK`, `RESERVE_COMMIT`, `ALLOC2_NO_POISON`) to production
  defaults and account for the 64 KiB windows in `summary.txt` — MEASURED: `c2-on5b` default stack
  passes all old guards, verify ALL PASS (docs/evidence/c3/summary.md).

C4: post-fatal hang threads now resolved against the TARGET module snapshot (the launcher's own
  module list was the reason 74/89 lines said `module=?`) — MEASURED build: verify ALL PASS;
  old dump classified statically 46 title / 15 system / 28 unresolved. Cause UNKNOWN, no fix
  (docs/evidence/c4/summary.md). The first `MODULEENTRY32W` copy had a wrong `dwSize` (1088 vs
  1080, `tlhelp32.h`); fixed and proven by a live-process snapshot test.

C5: docs/code/runner sync after the 3D-texture wall — MEASURED: the depth/UAV translation is a
  production default (5/5 ON vs 4/5 OFF), STATUS Reproduction == bounded_run.ps1 defaults,
  flag_lint OK, verify ALL PASS (docs/evidence/c5/).

D4a: fresh-region `IMG+0x5707b8c` heap-open failure -> committed texture on the failure path
  (larp heaps precedent; `RTC_SLOT85_HEAP_FALLBACK`) — MEASURED: D1's corrected slot-48 probe and
  D3's wall-thread ring named the cause; 5/5 ON have `5707b8c=0`, OFF reproduces it 3/5, the one ON
  run that met a fresh region returned `hr=0` from the committed branch; verify ALL PASS.
  Promoted to the production stack; W-fatal `0x2474606` remains open (docs/evidence/d4a/).
