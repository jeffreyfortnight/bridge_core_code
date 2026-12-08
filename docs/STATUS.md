# STATUS — bridge_core_2

Updated: 2026-12-07 (P-0061). This file wins over every other document. One line per closed wall lives in
`docs/HISTORY.md`; the code history is `git log`.

## Phase

E1k — the image must live past its first tick. Exit criterion: the process living ≥ 2 s past the
`E1K firsttick` marker on ALL threads. The per-export `PFIRST` line is NOT it (it appears in every
crashing run). `IDENT` and `PATCH` are confirmed.

## What is MEASURED here (this session)

- Reconstructed the flat snapshot into the `rtc/` + `proxy/` workspaces. MEASURED: 75 files placed,
  0 missing.
- `rtc` build + test: 6/6 tests pass. MEASURED.
- `proxy` seven module tests: alloc_shim 62, gfx_x 91, gfx_extra 30, apu_x 33, audio_x 28, chad_x 28,
  cred_x 28 — 300/300 pass. MEASURED.
- Proxy DLL build: 7 DLLs produced in `proxy-out`. MEASURED.
- `check --exe <image>`: 68 imported modules (47 api-set), 0 missing imports in 7 modules, `check: OK`.
  MEASURED.

## MEASURED launch (this session, 2026-12-06)

- **P-0025 (Qwen fix): 0x6eb888 NULL-descriptor wall GONE.** Root was heapwrap.rs: the descriptor-heap
  wrapper's GetCPU/GetGPU getters forwarded to PC slots 9/10 (MakeResident/GetDesc) with an out-param
  instead of PC slots 11/12 (GetCPU/GetGPU) by-value in RAX -> heap base = 0. Fixed (slots 11/12, by
  value). MEASURED: crash moved to a NEW wall 0xC0000005 (NULL read) in a DLL (thread 36468), i.e. the
  image now proceeds past the descriptor assert. (Qwen's other claims — PSO cache/0x85/0x300000 not the
  root — confirmed by our measurements.)

- The layer injects and patches on this machine: `IDENT ok=true`, 15 IAT hooks + file_trace, all 7
  proxies loaded. MEASURED (`rtc-<pid>.log`).
- Default launch (no `RTC_*` flags) stops at `IMG+0x1e1cfe9` `E_NOTIMPL` (slot 12
  `D3D12ConfigureVirtualMemoryX`) — the known FALSE wall. MEASURED.
- Full reproduction stack: the image boots through streaming (TileHeap 678/6236 MiB), records command
  lists (`ResetX hr=0x0`), creates CBVs, signals fences, reaches the game's own `Game Init / Frame 0`
  state, then crashes (game handler, exit `0x80000003`). No frame is rendered. E1k stays open. MEASURED
  (`substitute.log`, `rtc-<pid>.log`, game `*.crash.log`).
- Dump of the full-stack run: fault `IMG+0x1d52fa1` `rax=0x6798` (thread id), reached via
  `IMG+0x5b1b738` — the audio worker/job assert (carried P-0062), MEASURED (`dmp_exc.py`).
- With `RTC_APU_SKIP_ASSERT=1` (DIAG, default OFF): the audio assert is passed; the NEXT wall is
  `IMG+0xf2cc4b` — the 4th `XMemMapPhysicalPagesScatter` (4136 pages, tid 18204) receives an ALL-ZERO
  physical page array (`pages[0x0,...]`) -> honest FALSE / gle=87 -> image asserts. The 3rd identical
  request (tid 35104) succeeded (pages `0x52330...`). So a physical-allocation path returns success but
  leaves the page array zeroed. This is a REAL memory bug, NOT an over-strict assert -> must NOT be
  skipped. MEASURED (`rtc-typed-*.log`, `dmp_exc.py`).

## MEASURED launch (P-0027, 2026-12-06)

- **Symbolisation of the historical `rip=0` wall (`d3d12_xs.dll+0x33080`).** MEASURED:
  `python tools/resolve_rva.py proxy-out/d3d12_xs.dll.map 0x33080` (against the pre-change
  release build) -> `heapwrap::heap_get_gpu_handle +0x10`. That offset is the indirect
  `call rax` to the **real descriptor-heap vtable slot 12** (`GetGPUDescriptorHandleForHeapStart`),
  which was NULL. So the historical wall was the title calling the heap wrapper's GetGPU handle,
  and the real PC heap object had a NULL slot 12. (RVA is build-specific; after edits it shifts.)
- **Guard (default always-on, fires only on anomaly).** `heapwrap::heap_get_cpu_handle`/
  `heap_get_gpu_handle` now resolve the real slot, and if it is NULL/non-executable they log a
  `NULLSLOT kind=HEAP this=... real=... console_slot=.. pc_slot=.. real_vt_len=.. caller=<mod>+<rva>`
  line and return 0 instead of a `rip=0` access violation. `vt_audit` (RTC_VT_AUDIT, default OFF)
  scans wrapper vtables; it is a no-op when off, so production timing is untouched.
- **DoD status.** #1 (symbolised) MEASURED. #4 (`0x6eb888` not recurring) MEASURED across 4 runs.
  #2/#3 (a live `NULLSLOT` line) NOT obtained with the REPORTED repro flag stack: that stack now
  crashes EARLIER, before any descriptor heap is created, so `heap_get_gpu_handle` is never reached.
- **New current wall (MEASURED, reproducible without diag flags / with debug=false):**
  `IMG+0x555e3b1` `0xC0000005` write to `0x1` (rax=1 rcx=0x20 rdx=0x21 rbx=1 r8=1 r9=0x41), during
  `System Init` `Frame 0`, no proxy frame on the stack — a game-side NULL+1 write. This is the next
  wall in the chain (the proxy NULL-slot is gone). Repro: the then-current repro script (removed in
  A3; `tools/scratch/bounded_run.ps1 -LegacyXg -NoMixed -NoAllocExact -NoCmdList` reproduces older
  stacks), dump analysed with `tools/dmp_exc.py`. The historical `+0x33080` path is guarded should it recur.

## MEASURED launch (P-0028, 2026-12-06)

- **Config (Task A).** The REPORTED flag stack is applied 1:1 (launcher copies parent env; no
  `[env]` layer.toml support needed). MEASURED: `CFG fingerprint=0xeeaa2c71c1bf56fa count=30` in
  `%TEMP%/rtc-typed-<pid>.log`, `RTC_DESC_HEAP_ABI=1` present; `DEV CreateDescriptorHeap … hr=0x0`
  logged -> the heap path IS reached. No config drift.
- **Wall `IMG+0x555e3b1` characterised (Task B).** MEASURED: instruction `mov [rax], r8d`
  (bytes `44 89 00`), base `rax=0x1`; `rax` came from `HEAP GetCPUDescriptorHandleForHeapStart -> 0x1`
  (the game wrote a descriptor through the returned CPU base). `NULLRING` empty -> no layer
  `create_*` returned null; the bad pointer was the heap CPU handle, not a failed create.
- **Root cause = type confusion / wrong slot (Task D).** MEASURED: `HEAP REALTYPE … vt_len=12
  is_ID3D12DescriptorHeap=true`. PC `ID3D12DescriptorHeap` vtable = 12 slots: 8=GetDesc,
  9=GetCPU, 10=GetGPU. `heapwrap` forwarded to slots 11/12 (11 returned 0x1, 12 OOB) — the P-0025
  "slots 11/12" was wrong. GetCPU/GetGPU write the handle through a hidden out-param (rdx):
  `mov rax,[rcx+off]; mov [rdx],rax; mov rax,rdx; ret`. Fix: forward to real slots 9/10 AND pass
  rdx=&out. MEASURED after fix: `GetCPU -> 0x267d5350000`, `GetGPU -> 0x5678a01000000` (valid,
  non-zero); `NULLSLOT` does not fire; `IMG+0x555e3b1` gone (count 0); `rip=0` gone.
- **New current wall.** The image now passes System Init and reaches `Game Init` `Frame 0`, then the
  game handler exits `0x80000003` (known full-stack endpoint, no frame yet). MEASURED: crash.log
  `Game State: Game Init`; exit `-2147483645` (0x80000003). The `0x6eb888` int3 now surfaces as a
  WORKER-THREAD audio assert (`chad_x`/`audio_x`, `last_typed_call=none`) — the next layer (P3 audio),
  previously masked by the System-Init crash. So DoD #4 "0x6eb888 not recur" is only PARTIAL: rip=0
  gone, but 0x6eb888 recurs as the audio worker assert (not the descriptor issue).
- **DoD.** #1 (config+heap reached) MEASURED. #2 (555e3b1 + culprit named) MEASURED. #3 (real
  classified, valid handles, NULLSLOT live-once-then-gone) MEASURED. #4 partial (rip=0 gone;
  0x6eb888 recurs as audio worker assert). Gate: tools/verify.ps1 (see below).

## MEASURED launch (P-0029, 2026-12-06)

- **Task 0 — heap ABI CALIBRATED (standalone, no game).** MEASURED:
  `tools/scratch/heap_abi_probe.rs` (rustc standalone, links system32 d3d12.dll) creates a real
  PC device + SHADER_VISIBLE CBV_SRV_UAV heap and prints:
  `vt_len=12 owner=D3D12Core.dll vt=0x7ffa79ffb838` (SAME vtable the game uses),
  `slot9 GetCPU=0x2a73dbe0000`, `slot10 GetGPU=0x5678a00150000` (both via rdx out-param),
  `slot11 is_exe=true` (a real fn — calling it BY VALUE faults), `slot12=NULL` (OOB).
  VERDICT: this machine's D3D12Core heap is 12-slot with GetCPU=9/GetGPU=10 via out-param.
  The P-0028 fix is CORRECT; desc-mirror may trust the 9/10 bases. (The spec's assumed
  13-slot/by-value-11/12 is NOT this D3D12Core.)
- **Task A — audio assert characterised.** MEASURED (typed log, RTC_ACP_TRACE=1): the worker
  does ApuCreateHeap S_OK, AcpHalAllocateShapeContexts S_OK, ONE `AcpHal::SubmitCommand type=2
  notif=0x0` (no completion token needed), then XApuConnect S_OK, then spins forever on
  `XApuGetResultCount -> 0 (no decode server)` -> assert at IMG+0x1d52fa1 / IMG+0x6eb888
  (worker threads, chad_x/audio_x). So the blocker is the XApu DECODE RESULT QUEUE (not the ACP
  notification token). Added ACP blackbox flush (A1) + unmapped-token ring (A2); both empty
  because the worker asserts before submitting a notif-bearing command.
- **Task B — NOT cleanly solved (honest).** A dry "silence" result (RTC_APU_DRY_RESULT, default
  OFF, since reverted out of the repro) moved the wall from the assert to a `rip=0` (the worker
  dequeued the zeroed buffer, treated it as an object, called a NULL vtable slot). So a zeroed
  result is NOT a valid result object; the real fix needs the TITLE's XApu result format
  (RE of the result handler, multi-session). Code kept default-OFF as a diagnostic; the honest
  production wall remains the audio assert (0x80000003, Game Init).
- **DoD.** #0 (ABI calibrated) MEASURED. #A (assert condition + protocol) MEASURED. #B (worker
  passes init) NOT met — needs result-format RE. #C: descriptor walls (555e3b1/rip=0/6eb888-
  descriptor) stay gone; gate below.

## MEASURED launch (P-0030, 2026-12-06)

- **XApu pipeline IMPLEMENTED (default OFF, RTC_APU_XAPU_PIPELINE=1).** MEASURED: `typed_xapu.rs`
  now parses the connect input (pt/streams/queued/frames), and `XApuEnqueueCommand` /
  `XApuGetResultCount` / `XApuDequeueResult` implement the mf_x__xapu.h command→result pipeline
  (echo id/context/pointers, dry silence, monotonic totalCommandCount). Layout tests pass
  (CMD_ID=24, ACTIVATE=56, PROCESS=64, RESULT=80; context echoed). Gate ALL PASS.
- **KEY FINDING (contradicts the spec's root-cause hypothesis).** MEASURED (typed log): the title
  imports only 5 XApu exports and calls **only `XApuConnect` + `XApuGetResultCount` (197×)** — it
  NEVER calls `XApuEnqueueCommand` or `XApuDequeueResult`. It submits via
  `AcpHal::SubmitCommand type=2 notif=0x0` (acphal.dll) and then polls the XApu connection
  (xapu.dll). So `enqueue` returning E_NOTIMPL is NOT the blocker (it is never called); the real
  gap is the **AcpHal→XApu result linkage**: the submitted ACP command must produce an XApu result
  in the XApu connection (a real/dry decode server shared across the two DLLs).
- **DoD.** #A/#B NOT met — the title does not drive `XApuEnqueueCommand`, so the pipeline is
  correct-but-unused on this path. #C (no zeroed result) structurally guaranteed by echo_only_result
  (context/pointers never zeroed). #D: descriptor walls stay gone; gate ALL PASS.
- **Next.** Link AcpHal::SubmitCommand (typed_apu.rs) to the XApu connection (shared state) so a
  submitted command enqueues a valid XApuResult; then the worker's GetResultCount loop terminates.

## MEASURED launch (P-0031, 2026-12-06)

- **ACP→XApu bridge IMPLEMENTED (default OFF, `RTC_APU_ACP_XAPU_BRIDGE=1`, needs
  `RTC_APU_XAPU_PIPELINE=1`).** `AcpHal::SubmitCommand` (apu_x) finds `rtc_xapu_bridge_owe` in
  audio_x by a toolhelp export scan and records one owed result; `XApuConnect` allocates a 64 KiB
  PRIVATE tail past the title's `baseData` and flushes the debt into the connection queue. The only
  writes ever done are inside that tail. MEASURED: `BRIDGE owe tid=37616 +1 -> owed=1` ->
  `BRIDGE flush tid=37616 owed=1 -> queue=1 handle=... tail=...` (`rtc-typed-10884.log`).
- **The title now DOES dequeue (P-0030's "never called" no longer holds).** With the count > 0 it
  calls `XApuDequeueResult`: 161–163 results per run, all with non-zero pointers inside our tail
  (161–163 × 960 frames = 3.2–3.3 s of 48 kHz audio; the trace has no per-line timestamps, so the
  pacing is not claimed). MEASURED (`XApuDequeue tid=36552 ... out=0x1712e5f4000 -> S_OK`).
- **DoD #B NOT met, and the P-0030 model is FALSIFIED.** The `0x80000003` wall at `IMG+0x1d52fa1`
  is unchanged and fires on a DIFFERENT thread than the one polling/dequeuing
  (`last_typed_call=none`, tid≠dequeue tid), with an empty queue (bridge OFF) and with a full one
  (bridge ON). The predicate (code bytes at `IMG+0x1d52f41..`) is a thread-local one-shot init guard:
  if TLS byte `+0x1440` is already 1, then TLS qword `+0x1438` must be `-1`; at the trap it holds the
  thread's own id, i.e. the guard was entered and never released, then re-entered. So the worker does
  NOT wait for XApu results; the assert is an audio-job init re-entrancy. MEASURED.
- **Bridge OFF vs ON is behaviourally different, endpoint identical.** OFF: 165 `XApuGetResultCount ->
  0`, 0 dequeue. ON: chain + dequeues. Both end at the same assert set (`1d52fa1`, `6eb888`,
  `f2cc4b`), so no regression; `frames=0` (default) writes nothing at all. MEASURED (4 runs).
- **DoD.** #A MEASURED. #B half (dequeue with valid pointers) MEASURED, init still asserts ->
  NOT met. #C MEASURED (tail-only writes + two tests). #D MEASURED (4 runs, gate ALL PASS, descriptor
  walls stay gone). Next barrier named: `IMG+0x1d52ec0` (guarded one-shot init entered from the
  audio job thread `IMG+0x5b1b4f0 -> IMG+0x5b1b510` (type-2 dispatch) -> `IMG+0x5b1b738`); find which
  exit/throw skips the guard release (candidates: the 2590 `0xE06D7363` D3D12Core throws).

## MEASURED launch (P-0032, 2026-12-06) — the audio init guard is CLOSED

- **DoD #C — the culprit is named (MEASURED by intervention).** Our `slot 0x85`
  (d3d12_xs.dll; the label "CreatePlacedResourceX" is UNPROVEN — 0x85 lies past the 83-slot header
  table, see P-0040; the argument shape at the call site is a placed-resource create over a VA)
  called PC `CreatePlacedResource` with the title's
  console initial state `0x3`/`0x6`; PC rejected it with `E_INVALIDARG` (0x80070057) for
  30/30 textures (1x1 samples=4, 3840x2160, 2560x1440, 2048x2048, 1280x720, 640x360), while
  3/3 buffers (state `0xffffffff`) and every COMMON create succeeded. That failure is what the
  one-shot init took as "attempt returned NULL". Fix: create ALWAYS in COMMON (the first
  barrier carries the real state), and every texture that still cannot be placed goes to the
  committed pool (`state_for_layout`, gated by `RTC_SLOT85_MSAA=committed`). After the fix
  30/30 committed creates return hr=0x0 and slot 0x85 has no honest failure left.
- **DoD #D — the assert is GONE in 5/5 runs (MEASURED).** `IMG+0x1d52fa1` fired 6 distinct
  events per run before the fix (pids 35452, 18140) and **0** after it (pids 37040, 12852,
  36484, 36924, 37400); `0x6eb888` does not appear at all. `RTC_APU_SKIP_ASSERT` is not used
  and the image is never patched. Descriptor walls (`0x555e3b1`, `rip=0`) stay gone.
- **DoD #A — latch timeline (MEASURED, partial).** The P-0031 TLS latch is readable per thread
  (`TEB->[0]+0x1440` byte, `+0x1438` owner tid) and it discriminates: on slot-0x85 calls the
  DEV line prints `guard=0/0x0` on a thread that never entered and `guard=1/<own tid>` on one
  that did (6 / 19 / 8 occurrences in pid 37400). A set latch at OUR call site means "init in
  progress", not "failed". The release (`owner -> -1`) was never observed at a later fault
  site, so the closing fact is the re-entry trap, not the latch value — stated as such in the
  code. Reading it from a watcher thread is impossible: the latch is per-thread.
- **DoD #B — every `0xE06D7363` decoded to a type name (MEASURED).** 302 decoded lines, all
  the same type: `.?AV_com_error@@` from D3D12Core, `cta=+0x2fb010 n=1`, with the HRESULT in
  the thrown object's `+8` (`0x80070057` E_INVALIDARG, `0x8007000e` E_OUTOFMEMORY). `IN_INIT`
  (is the 3-attempt init helper's call frame on the stack) is `yes` on 36 lines, all on the
  root-signature/PSO thread (tid 35848); on the thread that died (25576) the last throw is
  `IN_INIT=no`. So H2 (unwind through the init frame) is NOT what closed this wall; H1 is.
- **New wall after the guard (MEASURED, open).** (a) `IMG+0xf2cc4b` in 3 of 5 runs — the P-0027
  all-zero physical page array (a real allocation failure, must not be skipped). (b) pid 37400
  got past it and died `0xC0000005` writing `0x217800` via `memset` (`VCRUNTIME140+0x1989`,
  `rep stosb`, size `0x2173a0`, caller `IMG+0x1712b25`): the destination and the size are the
  same order, i.e. a SIZE used as a pointer. No proxy frame on the stack, and `0x217800` never
  appears in our logs as a value we returned. It dies INSIDE the same init that now runs further.
- **Host state (MEASURED, blocks a new series).** Two retries at 23:17 died at `System Init` in
  7 s with free commit `0xaa944000` (2.7 GiB) vs `0x1bc89c000` (7.4 GiB) at 16:55 — the known
  "heap over a pool section costs commit until reboot" effect after 7 runs, NOT a regression
  (same binaries, `proxy-out` built 16:51, no relink). A reboot frees it.

## MEASURED launch (P-0033, 2026-12-07) — diagnostics, ABI audit, commit budget

- **Page numbering (A1) is sound.** `abi_pages.rs` encodes the console rule (64 KiB pages counted
  in 4 KiB frames, so a number is a multiple of 16 and must survive `>> 4` / 21 bits / `<< 4`) and
  `page_pool` counts every issued number: MEASURED `PAGENUM min=0x10 max=0x1bdb20 unaligned=0
  over_ceiling=0 zero_issued=0 issued_total=114096`, and the allocator's own out-array read-back
  never mismatched. H2.1/H2.2 refuted.
- **ABI audit (A2)**: the DStorage request (0x48) and `D3D12_RESOURCE_DESC` (56) match field for
  field and are now locked with `offset_of!` asserts (`docs/evidence/p-0033/abi_audit.md`). H1.1 and
  H1.4 (struct shift, title reading our file object) are refuted by reading; the reference's
  bit22/bit23 source-flag split disagrees with our code and is recorded as an open discrepancy.
- **Diagnostics (A3)**: `RTC_DIAG_FAULT_CTX` (one-shot dump at an access violation: registers,
  0x40 code bytes at rip, 0x400 of stack, a 0x100 scan of every readable register for the faulting
  value, plus the page ledger) and `RTC_DIAG_PAGE_LEDGER` (512-record ring of page-array events),
  both default OFF; `tools/fault_ctx.py` reads them offline.
- **Commit budget (W3): corrected in P-0037.** The 11 GiB a run "ate" comes back **within 5 s**
  of the process exiting (`free_before=43994 -> immediate=32856 -> +5s=43630 -> +120s=43825`), so
  the P-0033 reading ("held until reboot") was a sampling artifact. What remains is a slow drift
  of ~350 MiB per run, which the preflight threshold tolerates for ~20 runs. The launcher still
  refuses a starved run (`RTC_PREFLIGHT_COMMIT_MB`, exit 3). `RTC_POOL_COMMIT=demand` (SEC_RESERVE)
  keeps the commit flat but the image dies at `IMG+0x19f4f58` right after `D3D12XboxCreateDevice`
  in 3/3 runs, so it is NOT enabled.

## MEASURED launch (P-0034, 2026-12-07) — W2 closed, `IMG+0xf2cc4b` gone

- **Cause (MEASURED, two defects in our own mapping).** The title re-scatters over a range it
  already mapped: after a zero-page "clear" our `unmap` used `UnmapViewOfFile`, which leaves the
  page `MEM_FREE` instead of restoring the placeholder, so the next `MapViewOfFile3` with
  `MEM_REPLACE_PLACEHOLDER` failed with `ERROR_INVALID_ADDRESS`:
  `PHYS map3 fail i=0 ... split=0 gle=487 vq_state=0x10000`. Second defect: the LAST page of a
  large placeholder cannot be split, `PHYS placeholder fail i=99775 va=... vq_state=0x2000`.
- **Fix.** `release_one` releases a page with `VirtualFree(addr, PAGE, MEM_RELEASE |
  MEM_PRESERVE_PLACEHOLDER)` so the placeholder returns; `ensure_placeholder_page` rebuilds a
  one-page placeholder when the split is refused (never releasing more than one page); the
  pre-split result is no longer ignored and a failure logs the exact step. The scatter also rolls
  back a partially applied batch and logs `SCATTERFAIL i/n va page gle kind`.
- **Result: 5/5 runs, deterministic.** `IMG+0xf2cc4b` 6 events -> **0**, scatter calls 11/11
  `ret=1`, 0 `SCATTERFAIL`, 0 placeholder failures; `1d52fa1`/`555e3b1` stay 0; slot 0x85 7 placed
  + 30/30 committed textures. MEASURED (pids 5296/24112/7432/19584/24524,
  `docs/evidence/p-0034/`).
- **New wall (MEASURED, deterministic 5/5).** `IMG+0x6eb888` fires 6 times and the process dies on
  a garbage indirect call: `0xC0000005` write to `0xffffffff00000001` with `rip` equal to it. The
  game now creates more resources than before (7 placed vs 1) and dies in ~10 s of game time. The
  W1 memset (`IMG+0x1712b25`) is NOT reached in these runs, so W1 remains open and unmeasured.

## MEASURED launch (P-0035, 2026-12-07) — descriptor-heap diagnostics + console ABI map

- **The console object model is a FUNCTION TABLE, not a COM vtable** (MEASURED by reading the
  trusted local header): `IGraphicsUnknown` = `{ m_pFunction @0, flags @8, m_RefCount @12 }`, and
  `ID3D12DescriptorHeap` adds `GetDesc(pHeap,pDesc)` (OUT-PARAM), `GetCPU…Start` and
  `GetGPU…Start` (by value) at table slots 8/9/10 — the same indices our wrapper already exposes.
  Device slots 14/15 = `CreateDescriptorHeap`/`GetDescriptorHandleIncrementSize`. Slots **0x85 and
  0x56 are beyond the 76-entry device table** (max 82), so those two labels in earlier STATUS
  entries are unproven; map in `docs/evidence/p-0035/vtable_map.md`.
- **The title hands us its own descriptor memory (placement).** MEASURED:
  `DESCHEAP create type=0 count=1245184 … placement_addr=0x130bf560000 placement_size=0x2600000
  expect=0x2600000 placed=true`. 1 245 184 × 32 = 0x2600000 exactly. Sampler/RTV/DSV heaps carry
  no placement (stale tail), so the strict `size == count * increment` rule separates them.
- **The title never calls `GetDesc` or `GetDescriptorHandleIncrementSize` on this path**
  (0 hits each). The "garbage capacity/increment from those slots" branch is refuted.
- **The assert context (BREAKCTX, `RTC_DIAG_BREAKCTX`)**: at `IMG+0x6eb888` every descriptor
  register is 0 and **`r14 = 0xffffffff00000000`**; the later fatal call is `0xffffffff00000001`
  = `r14 + 1`. That is the title's slot allocator widening a 32-bit "no slot". The int3 sits right
  after a `jmp` (`e9 42 ff ff ff cc`), i.e. it is an unreachable-trap, not a value check.

## MEASURED launch (P-0036, 2026-12-07) — console heap contract tried, H1 REFUTED

`RTC_DESC_HEAP_CONSOLE=1` (default OFF): slot 14 honours the placement (heap base = the title's
address), heap slot 8 writes the console desc through the out-param, slot 15 returns the console
increments 32/16/128 (pure `console_increment`, unit-tested). MEASURED active
(`HEAP GetCPUDescriptorHandleForHeapStart -> 0x19c00000000 (console base)`) and MEASURED
ineffective: `0x6eb888` stays at 6 events and the fatal `0xffffffff00000001` is unchanged in 3/3
runs. So the heap-base mismatch is NOT the cause; the wall is inside the title's slot allocator
(free-list not what it expects, or genuine exhaustion). Flag stays OFF, not in the repro stack.

## MEASURED launch (P-0038, 2026-12-07) — `IMG+0x6eb888` NAMED: it is a failed create, not an allocator

- **The spec's model is refuted by reading the image** (`docs/evidence/p-0038/alloc_state_map.md`,
  `tools/disasm.py`): `IMG+0x320090` is a leaf descriptor packer; `IMG+0x6eb740` is a descriptor-range
  builder whose ONLY precondition is `test rcx,rcx; je 0x6eb888`; `0xffffffff00000000` is a constant
  the title builds (449 `movabs` sites) = the console "unbound descriptor" payload, not a return value.
  No head/cursor/limit field exists anywhere on this path.
- **Verdict tree, all four branches refuted, one new branch measured:** H5 (uninitialised state) — the
  state at heap creation is a valid placement; H4 (exhaustion) — the DR entry count is nowhere near a
  capacity; H2-CPU — no head field to write; H2-REMAP — `tools/placement_ledger.py` finds 0 of our
  operations naming the placement range (2 ops scanned). The assert is `rcx == 0`, and `rcx` is the
  return of `IMG+0x6ebaa0` (create wrapper) — i.e. **a FAILED CREATE**.
- **The failing create is device slot 0x85** (a placed-resource create over a VA; the label is
  argument-derived, see P-0040). MEASURED chain: call #38 (`va=0x261f3371c20`, region
  `0x896ff000`, a 32 KiB buffer) -> `OpenExistingHeapFromAddress hr=0x8007000e` (E_OUTOFMEMORY,
  after 37 previous calls each opening a NEW multi-GB heap over the whole growing region) ->
  `0x6dc20` false -> `0x6ebaa0` NULL -> caller `IMG+0x5b04092` passes NULL to `0x6eb740` -> int3.
  Control experiment (`tools/scratch/addr_heap_probe.rs`): the runtime accepts the shape, it is the
  accumulation of multi-GB heaps that runs the budget out.
- **Placement recognition is valid in one run** (P-0038 §1.1, MEASURED):
  `placement_addr == GetCPU == GetGPU == 0x2dac2b50000`, `size == count*32`.
- **Instrument (default OFF, no image patch):** `RTC_DIAG_DESCALLOC` (DR0/DR1 exec, DR2 one-shot
  return, DR3 write watch, per-thread arming), state snapshots at heap-create/first-hit/assert, and
  `tools/placement_ledger.py`. MEASURED caveat: a DIAG run is NOT comparable to the production stack —
  a breakpoint on the hot `IMG+0x6dc20` (1e6 single-steps) makes the run die earlier at `0x2215c35`.
  What it did show: the wrapper is called 61 times in a retry loop with `r8=0xffffffff00000001`
  from a second site `IMG+0x1edbfdd`, each returning 0.

## MEASURED launch (P-0039, 2026-12-07) — heap cache removes E_OUTOFMEMORY; the wall stays OPEN

`RTC_SLOT85_HEAP_CACHE=1` (default OFF, not in the repro stack): one opened heap per allocation base,
reused while the placement offset lies inside it. MEASURED 4 runs: `OpenExistingHeapFromAddress`
calls 38 -> 2, `hr=0x8007000e` 1 -> **0**, cache hits 10. The fatal execute fault at
`0xffffffff00000001` is GONE in 3/4 runs. But `0x6eb888` is still 2–3 events and the run is SHORTER
(slot 0x85 placed 7 -> 1, committed 30 -> 11): the assert becomes unhandled (`UEF ... exit
0x80000003`). A shorter run is not a closed wall -> **not 5/5, wall NOT closed, flag stays OFF**
(`docs/evidence/p-0039/`).

## MEASURED launch (P-0040, 2026-12-07) — device-table labels, W3 preflight, regression 3/3

- **Device table from the vendored header** (`tools/table_map.py`): 83 slots, 0..82, with
  `14 CreateDescriptorHeap`, `15 GetDescriptorHandleIncrementSize`, `57 DeserializeGraphicsPipelineStateX`,
  `82 CreateCounterSetX`. The proxy's name table now covers all 83 slots (44..82 were logged as `?`).
  **Slots 0x56 (86) and 0x85 (133) are OUTSIDE the table** -> their old names were unproven: 0x85 is
  logged as `[label UNPROVEN … argument shape = placed-resource create over a VA]`, 0x56 stays
  UNKNOWN. Pinned by a unit test.
- **W3 preflight relaxed:** the launcher sleeps 8 s after the target exits before reading free
  commit (P-0037 measured the return within ~5 s) and tags the line `(measured 8 s after exit)`;
  `RTC_COMMIT_TRACE` samples 30/120 s for the ~350 MiB/run drift. A reboot is a convenience, not a gate.
- **Regression, standard stack, no DIAG (MEASURED 3/3 identical, pids 27392/28612/24504):**
  `0x6eb888` = 6 (wall open), `0x1d52fa1` = 0, `0x555e3b1` = 0, slot 0x85 placed 7, committed 30/30,
  wall `0xC0000005 execute(DEP) 0xffffffff00000001`, free_before 35904/35570/35211 MB.
  `tools/verify.ps1` ALL PASS.

## MEASURED launch (P-0041, 2026-12-07) — why the cached run was shorter (A/B)

- **Per-create log** `RTC_DIAG_CREATE_LOG=1` (default OFF) writes one `CREATE kind=…` line per
  placed/committed create (heap, heap_size, heap_flags, offset, width, flags, state, hr, cache,
  caller); `tools/scratch/create_ab.py` diffs two runs. MEASURED (pids 23652 vs 26776):
  `placed_ok 7 -> 1`, `committed_ok 30 -> 11`, and the assert MOVED from site 1 (`0x5b04097`) to
  site 2 (`0x1edc00c`) where it became unhandled — the run was shorter because it died earlier.
- **The decisive pair** (same desc, same offset, same call): OFF `heap_size=0x89700000
  heap_flags=0x421 flags=0x14 hr=0x0`; ON `heap_size=0x400000 heap_flags=0x84 flags=0x4
  hr=0x80070057`. `GetDesc` under the cached pointer reported a different (4 MiB) heap: D3D12Core had
  recycled the object. `heap_flags` feeds `translate_resource_flags`, so the resource lost
  `ALLOW_CROSS_ADAPTER` and the placement was rejected.
- **Cause (MEASURED)**: the per-call path released the heap after every create; harmless when each
  call opened its own heap, fatal for a shared cached one — it dropped the cache's only reference
  (open 1 + AddRef 2 -> release 1; next call release 0). Control probe: AddRef/Release on a PC heap
  behaves normally, so the bug was ours (`docs/evidence/p-0041/create_sites.md`).

## MEASURED launch (P-0042, 2026-12-07) — `IMG+0x6eb888` CLOSED (6 -> 0, 8/8 runs)

- Fix: the cache owns one `AddRef` per heap and a heap handed out by the cache is **never released by
  the per-call path** (`from_cache`); a larger re-open replaces the entry and releases the old one
  (`HEAP_CACHE close … live=N`); the table decision is pure and unit-tested.
- **MEASURED 8/8 runs (pids 26144/26712/21100/4068/29092/24116/16616/19072):** `0x6eb888` **0**
  (was 6), slot 0x85 placed **9** (was 7 — more, not fewer), committed **30/30**, `1d52fa1`/`555e3b1`/
  `f2cc4b` = 0, scatter 11/11 `ret=1`, PAGENUM unaligned 0. Heap budget: 3 heaps per run instead of 38.
- The second create site (`caller=+0x6dd8b`) now gets `hr=0x0` for all 8 of its placements where the
  broken cache answered `E_INVALIDARG` at `offset=0xe770000`.
- **The fatal `0xffffffff00000001` execute fault REMAINS and is a DIFFERENT wall** (it persists with 0
  asserts, so "the NULL descriptor is later called" is REFUTED). At the fault `rcx` points at an X.509
  certificate blob, the title reads its first qword as a table pointer and calls entry `+0x50`, which
  holds `0xffffffff00000001` — a title-side object/type confusion in the credential path.

## MEASURED launch (P-0043, 2026-12-07) — cache lifetime + regression

- `HEAP_CACHE open/close … live=N` in the typed log: 3 opens, live=1..3 (one heap per allocation
  base), `close`=0 because `GetDesc` reports the reservation size and no base was re-opened larger;
  the replace path exists and is unit-tested. No per-run drift increase (free_before 37415/36581/36906
  MB over the regression series).
- Regression, production stack (now includes `RTC_SLOT85_HEAP_CACHE=1`), 3/3 identical (pids 24116/
  16616/19072): `0x6eb888` = 0, placed 9, committed 30/30, wall = the credential fault.
  `tools/verify.ps1` ALL PASS.

## MEASURED launch (P-0044, 2026-12-07) — the credential hypothesis is REFUTED; the wall is `XGTextureAddressComputer`

`RTC_DIAG_CRED_TRACE=1` (default OFF, diagnostic only, pid 18464): `cred_x`/`xcrdapi.dll` exports only
`DStorageGetFactory`. Its one call returns `class=OUR_OBJECT` at `out=0x7fffafc27678` (`caller=IMG+0x1d8e4f5`);
the file/queue/status objects it creates are our objects too. No DER certificate or unknown blob is
returned. At the fatal fault `rcx=0x2853960b4b0` matches, line for line, the object created two lines
earlier by `XGCreateTextureComputer` (`obj=0x2853960b4b0 vtbl=0x7fffb1af9d20`); its first qword is
that vtable. The X.509-looking bytes are **past our 8-byte `Computer` allocation**, not a credential
object. Refuted: "credential type-confusion in chad_x/xcrdapi". MEASURED
(`docs/evidence/p-0044/cred_trace.txt`).

Consumer (MEASURED, image read-only, `.pdata` bounds `IMG+0x3441f0..0x3443a2`): `IMG+0x344235` calls
the IAT thunk `IMG+0x5f3ff40` = `xg_xs.dll!XGCreateTextureComputer`; `IMG+0x34426f`/`0x344283` load
`r10=[rcx]` and call `[r10+0x50]`. Seven arguments match
`XGTextureAddressComputer::GetResourceTiling` (including capacity-in/count-out and 12-byte
`XG_SUBRESOURCE_TILING` records). Trusted local GDKX `xg_xs.h` is vendored in `gdkx/` and locks a
14-slot table with slot 10 at `+0x50`; larp (GPL, PRECEDENT only) agrees. Our table has **9** slots
(`qi/release/notimpl...`), so slot 10 is an out-of-bounds read of `0xffffffff00000001`. Full verdict:
`docs/evidence/p-0044/cred_consumer.md`. `tools/verify.ps1` ALL PASS. No fix in this commit.

## MEASURED launch (P-0045, 2026-12-07) — sentinel execute wall CLOSED (5/5 final series)

`RTC_XG_COMPUTER=tiling` (default OFF; `legacy` keeps the 9-slot A/B object) builds a 14-slot
`XGTextureAddressComputer` table from the vendored GDKX `xg_xs.h`: slot 10 = `GetResourceTiling`,
all six out-parameters written, `E_INVALIDARG` on an unwritable out, `E_NOTIMPL` on an unsupported
swizzle, honest `S_OK` only with derived values. The credential wrapper from the spec was NOT built —
P-0044 refuted that hypothesis. MEASURED final 5 consecutive runs (pids 8200/24764/11892/22820/24116):
sentinel execute `0xffffffff00000001` **0** (was fatal), `0x6eb888` = 0, `0x1d52fa1` = 0,
`0x555e3b1` = 0, `0xf2cc4b` = 0, placed 9, committed 30/30, PAGENUM unaligned 0, 31 tiling calls/run.
`E1K firsttick` appears once per run. `tools/verify.ps1` ALL PASS.

Honest outlier: across 10 runs, run 4 (pid 13356) died early at `IMG+0xf2cc4b` (6 events, placed 3),
so that older wall is INTERMITTENT under this stack; 9/10 runs had the new wall. The final five
consecutive runs are 5/5, which is the closure gate. A/B `legacy` still fails honestly (AV read
`0x24`), but the exact sentinel byte is not bit-reproducible after adding the second static table.
Full evidence: `docs/evidence/p-0045/`.

## MEASURED launch (P-0046, 2026-12-07) — regression 3×, no added DIAG

Production stack (pids 7732/13872/23916): sentinel execute 0 in 3/3, `0x6eb888` 0,
`0x1d52fa1` 0, `0x555e3b1` 0, `0xf2cc4b` 0. Two runs end at `IMG+0x51fbd71` with placed 9,
committed 30/30 and 31 tiling calls; run 2 took an alternate earlier path
(`IMG+0x25a087d`, `rcx=0`, placed 3) and was killed by the 45 s launcher timeout. The wall is
therefore NOT identical 3/3; all three still have `E1K firsttick` once and zero sentinel executes.
`tools/verify.ps1` ALL PASS. Evidence: `docs/evidence/p-0046/`.

## MEASURED launch (P-0047, 2026-12-07) — hash table named, verdict H-A (refined)

`IMG+0x51fbd71` is an isolated int3 trap, not a failed hash lookup. The gate is
`0x51fbbae call IMG+0x3441f0; 0x51fbbb3 test al,al; 0x51fbbb5 je 0x51fbd71`. `IMG+0x3441f0` is the
texture-layout consumer that calls `XGCreateTextureComputer` and `GetResourceTiling`, then returns a
success flag. The table itself is a 256-bucket, 16-byte-entry interner written by the same function
(`IMG+0x51fb680`): qword hash at +0, sequence id at +8; base/count globals `IMG+0x92a7f40`/
`IMG+0x92a7f38`. MEASURED snapshot at the int3: base `0x192c8b15310`, count 256.

`RTC_DIAG_HASH_TRACE=1` (default OFF) logs the table and tiling outputs. In the run that reached the
wall, the last two `GetResourceTiling` calls before the trap are the two known bad `fmt=65`
`grade=HYPOTHESIS` calls (`shape=128x128x1`, `tiles=32/16`). Format 65 is A8_UNORM = 1 byte/texel
(**REPORTED** from the trusted local format table; larp GPL read as DATA only). DR0/DR2 arming at the
scan entry produced 0 entries and shifted the run to `0xf2cc4b` — DIAG changes timing, recorded
honestly. Verdict: **H-A with refinement** — tiling is on the causal path through the consumer's
success flag, but the int3 is not a null lookup; only the P-0048 fix test can upgrade correlation to
causation. Evidence: `docs/evidence/p-0047/`. `tools/verify.ps1` ALL PASS. No fix in this commit.

## MEASURED launch (P-0048, 2026-12-07) — exact tiling added, hash wall NOT closed

`RTC_XG_TILING_EXACT=1` (default OFF) replaces the guessed format/aspect table with factual DXGI
bytes (format 65 = 1 byte/texel) and the clean-room AMD addrlib thin-block rule; unknown formats now
fail honestly with zeroed out-params. MEASURED 5/5 production runs: 0 `grade=HYPOTHESIS` (was 2),
format 65 now `shape=256x256 tiles=8/4 grade=DERIVED`, but `IMG+0x51fbd71` stays at 6 events in
5/5. Sentinel execute, `0x6eb888` and `0xf2cc4b` stay 0; placed 9, committed 30/30. Therefore the
format-65/aspect defect was real but **not sufficient** to cause the wall: H-A as a complete cause is
REFUTED by intervention. The gate is not in the production stack; no wall closed. Note: the
task's RGBA8 256x256 expectation conflicts with the addrlib rule (RGBA8/64KB = 128x128; A8/64KB =
256x256); the documented rule was implemented and the discrepancy recorded. Evidence:
`docs/evidence/p-0048/`. `tools/verify.ps1` ALL PASS.

## MEASURED launch (P-0049, 2026-12-07) — scatter race NOT reproduced (20 runs)

`RTC_DIAG_SCATTER_RACE=1` (default OFF) now logs one `SCATTER_RACE` per exported
physical map/clear/scatter call and one `SCATTER_SPAN` per contiguous VA span,
with `tid`, monotonic `t0/t1` in ns, half-open range, outcome and `gle`.
`tools/scatter_race.py` (std-only, `--self-test` PASS) reports cross-thread
pairs overlapping in both time and VA. MEASURED 2 diagnostic runs, lock OFF:
17 calls / 19 spans each, on several tids, **0 overlap pairs**, 0 `SCATTERFAIL`,
0 `gle=487`. No `PAGELEDGER` dump was emitted, so the P-0033 ledger comparison
with title writes is UNKNOWN. DIAG perturbs timing; its endpoint is not a wall
verdict.

Gated `RTC_XMEM_SCATTER_LOCK=1` (default OFF) serializes the whole export call.
MEASURED A/B, 10 production runs with it and 10 without: `0xf2cc4b` **0/20**,
alternate AV `0x25a087d` **0/20**, `SCATTERFAIL` 0/20, sentinel 0/20,
`6eb888`/`1d52fa1`/`555e3b1` 0/20, 11/11 scatter `ret=1`, placed 9, committed
30/30, `E1K firsttick` once and PAGENUM unaligned 0 in every run. The terminal
unhandled wall stays `UEF at=IMG+0x51fbd71` (6 distinct events per run).
Verdict: **H-C is not supported**; the historical 1/10 and 1/3 intermittent
events stay REPORTED with cause UNKNOWN. The lock is NOT in the production
stack and no causal fix is claimed. Evidence: `docs/evidence/p-0049/`,
`docs/evidence/p-0049-diag/`. `tools/verify.ps1` ALL PASS.

Separate MEASURED detail (not a P-0049 verdict): most runs also have 12
VEH-handled `AV read` events from `NTDLL+0x43aef`, target `rax+4` ending
`0x4434`; they are handled, and the unhandled endpoint remains the int3 above.

## Current wall (MEASURED, P-0051)

With the fix stack `RTC_XG_COMPUTER=full RTC_XMEM_SCATTER_MIXED=1` (both default OFF), the terminal
int3 `UEF at=IMG+0x51fbd71` is **CLOSED: 6 -> 0 in 5/5**. On the `RTC_DEV_CMDLIST_LAYOUT=1` path
the next wall is `IMG+0x5707b8c`; P-0061 measured it as a failed title-side object create whose
key is the title's own global, and REFUTED the proposed slot-86 causality (see P-0061 section).
Its cause remains UNKNOWN. Guard counts in those five runs:
`f2cc4b=0`, `1d52fa1=0`, `555e3b1=0`, `6eb888=0`, sentinel=0, placed 24-63, committed 48-66,
scatter `ret=1` 31-32/run, `E1K firsttick` 1/run, PAGENUM unaligned 0. `E1k` (≥ 2 s past
`firsttick` on ALL threads) remains OPEN — no frame yet.

New endpoints, recorded and NOT skipped: `IMG+0x344196` (3/5, int3, 7-11 handled events; same
descriptor family, reached from `IMG+0x51fbdb5`, not yet disassembled) and `IMG+0x56b69` (2/5,
AV read at `0xffffffffffffffff`, 6-10 duplicate handler lines — one fatal event, see P-0056).
The baseline `tiling` stack still ends at `IMG+0x51fbd71`; the fix is opt-in.

**P-0050 verdict (MEASURED, `docs/evidence/p-0050-diag/`).** The 14-slot trace (261 calls) showed
slots 1 (91), 2 (2), 8 (137), 10 (31) only; UINT64 slots 3..6 were never called, so the
`0x80004001` poison is a real header defect but not this wall's cause. Static disassembly
refuted the QWEN `rcx+0xc` candidate: `rcx` at `IMG+0x3441f0` is the title's own stack
descriptor and the title sets bit `0x10` itself. The last tiling call before the trap reported
`mips=9 standard=9 packed=0`, rejected by `IMG+0x3442af` (`standard >= 7`).

**P-0051 fix (MEASURED, `docs/evidence/p-0051-fix/`).** `full` implements the `xg_xs.h` split
(`standard=1`, `packed=8` for that producer), type-correct UINT64 stubs, and a filled
`XG_RESOURCE_LAYOUT`. The further-progressed run exposed a mixed physical-page array
(`pages=170 zero=149 nonzero=21`), which the gated `mixed` path maps/unmaps per element instead
of refusing with `gle=87`. Intervention moved the named wall to 0 in 5/5, so the cause is
now MEASURED, not a hypothesis. No image patch and no skip-assert.

**P-0052 regression (MEASURED, `docs/evidence/p-0052-regression-*`).** After the P-0051 commit,
5/5 fix-stack runs had `51fbd71` 0, all guards 0, sentinel 0, scatter `ret=1` 31-32, placed 63,
committed 66, PAGENUM unaligned 0, and all ended at `IMG+0x344196` with no alternate AV;
5/5 baseline runs still ended at `IMG+0x51fbd71` with the same guards 0, placed 9, committed 30.
No default behavior changed. `tools/verify.ps1` -> ALL PASS. E1k remains OPEN.

**P-0053 static (MEASURED, `docs/evidence/p-0053/`; NO launch).** `IMG+0x344196` is a 32-bit
overflow assert in `IMG+0x343e80`: the high dword of `D3D12_RESOURCE_ALLOCATION_INFO.SizeInBytes`
from device slot 25 (`GetResourceAllocationInfo`, `+0xc8`) must be 0 and the alignment must be
`0x1000`. It is not a direct check of XG slot 2/8/10 data. Our `alloc_info::FAILED.size =
u64::MAX` is the candidate producer (HYPOTHESIS until one bounded run with
`RTC_SLOT25_TRACE=1`). `IMG+0x56b69` is the store of a 16-byte command record through
`[r14+0x18]`; P-0056 refuted the `== -1` model (see P-0056 below). Slots 8/9 have a confirmed
header-vs-code contract defect (linear memcpy instead
of plane/subresource tile offset and detile; slot 9 also has wrong arity), not yet proven
causal for either endpoint. Format 65 and `thin_block` are fixed in `full` by construction
and unit test.

**P-0054 bounded (MEASURED, `docs/evidence/p-0054-confirm/`, `p-0054-fix5/`).** One confirming
run with `RTC_SLOT25_TRACE=1` showed the last device slot 25 call returning
`size=0xffffffffffffffff align=0` for format 118 (`D16_UNORM_S8_UINT`); the missing factual
format bytes in `alloc_info::texel_block` were the cause of `IMG+0x344196`. The gated
`RTC_ALLOC_INFO_FORMAT_EXACT=1` table closed that endpoint **7 -> 0 in 5/5** bounded runs.
`IMG+0x56b69` was counted as "10 handled AV events per run"; P-0056 measured **one fatal
exception per run**, logged once per proxy module (6 lines). Its writer is not a `-1` store, so
the P-0054 gate is NOT fully met and E1k stays OPEN. Slots 8/9 remain a
documented contract defect, not proven causal here. `verify.ps1` -> ALL PASS.

**P-0055 bounded regression (MEASURED, `docs/evidence/p-0055-post-commit/`).** One post-commit
fix-stack run (pid 2652, 24.11 s, free 38.37 -> 38.24 GiB) ended at `IMG+0x56b69` with
`0x344196` 0; one baseline run (pid 5936, 20.74 s) ended at `IMG+0x51fbd71`. No timeout, stale
process, `f2cc4b`, or sentinel. Free commit drifted 39.2 -> 38.1 GiB across the bounded series,
still above the 12 GiB refusal threshold; the heap-cache debt stays recorded. **E1k probe NOT
achieved**: `E1K firsttick` is present, but the title dies at `IMG+0x56b69`; no ≥2 s
all-thread survival was measured, so E1k stays OPEN and no phase tag is added.

**P-0056 cursor verdict (MEASURED, `docs/evidence/p-0056/`).** The `== -1` model is **REFUTED**.
`IMG+0x56b69` is the store of a 16-byte command record through `[r14+0x18]`; the only guard is an
unsigned `cmp rax,[r14+0x28] / jb`, so `-1` can never reach it. In two runs `[r14+0x18]` was our own
`ObjWrap` magic `0x52544f424a570000`: `r14` is the `Kind::List` handle we return from
`CreateCommandListX`, and the title encodes commands into it (`+0x18` cursor, `+0x28` end, `+0x140/
+0x141/+0x143` flags, grow entry `[[r14]+0x70]`). The VEH `access=read target=-1` is the kernel's
report of a **non-canonical** access (#GP leaves `CR2` stale). "10 handled AV events/run" was
6 `VEH` + 4 `UEF` lines sharing `at=IMG+0x56b69`; it is **one fatal exception**. The p-0056 bounded
run (pid 7556, 26.62 s, `0x344196` 0, slot25 fail 0) reproduced it, and all 625
`CreateCommandListX` out-pointers are stack temps, none equal to the title's field — our layer never
wrote it. No fix is claimed: the repair is object **shape** (writable record stream), a new gated flag
default OFF, gated on the same ≥5/5 criteria.

**P-0058 E1k probe (MEASURED, `docs/evidence/p-0058/`).** `tools/scratch/e1k_probe.py` reads a
bounded log: pid 7556 `E1K firsttick` at line 15 097 of 162 000, 18 tids after it, 22 fatal lines
later (the `0x56b69` VEH copies and `UEF`); pid 2652 the same (15 093 / 163 140). **E1k stays
OPEN** — the marker sits at ~9 % of each log and the `0x56b69` AV closes it, so no frame is
presented; the `≥ 2 s` half is additionally unprovable from logs (no wall-clock field). placed /
committed spread 136/97 (pid 7556) and 113/83 (pid 2652) is timing of the same stack, not a wall.

**P-0059 console List object (MEASURED, `docs/evidence/p-0059/`).** `IMG+0x56b69` is **CLOSED**:
7/7 ON runs (`RTC_DEV_CMDLIST_LAYOUT=1`) have `at=IMG+0x56b69=0` and die at 28.8–31.7 s, past the
26.62 s point where P-0056 reproduced the wall. The handle we return from `CreateCommandListX` is
now the console object from `d3d12_xs.h`: `m_pFunction` +0x00, bits +0x08, `m_RefCount` +0x0C,
`m_Type` +0x10, `m_Putter` +0x18 (5×u64 zero), `m_Reserved2[64]` +0x40, `m_cpuState` +0x140,
`m_GraphicsRootPacketHeader[128]` +0x144, `m_ComputeRootPacketHeader[128]` +0x344,
`m_GraphicsPSOShadow[8]` +0x544; our bookkeeping sits **behind** the console region at +0x968
(size 0x9A0, offset asserts in `objwrap.rs`). `put/limits = 0` forces every command to the
out-of-line table: pid 9932 logs 5 `Dispatch` calls as `OBJ LIST slot=0xe off=0x70 … rdx/r8/r9 =
5/5/0x21`, 625 console wraps, guards `1d52fa1/555e3b1/f2cc4b/6eb888 = 0`, `PAGENUM unaligned = 0`,
`sentinel = 0`. OFF keeps the old 0x38-byte wrapper and is unchanged. E1k stays OPEN: every ON
run now stops at `IMG+0x5707b8c`, a title `int3` null-lookup assert (key `rsi = 0`, result
`rax = 0`, container `rcx` starts `{0xff, 0x2d8}`, caller `IMG+0xcc2673`), with no proxy frame on
the stack — the wall is named, its cause is UNKNOWN. OFF did not reproduce `0x56b69` this session
(pid 22928 died earlier at `IMG+0x2474ce1`).

## MEASURED static + DIAG (P-0061, 2026-12-07) — slot 86 named; `0x5707b8c` hypothesis REFUTED

- **Slot map corrected (MEASURED, trusted local header + `tools/table_map.py`).** The base device
  table is 83 slots (0..82), but `D3D12Device1_Function_Table` adds 83/84/85 and
  `D3D12Device2_Function_Table` adds **86 (`0x56`, offset `0x2b0`) `CreatePipelineState`**.
  `SerializeGraphicsPipelineStateX` is slot 56 (`0x38`), `DeserializeGraphicsPipelineStateX` is
  57 (`0x39`), `CreateGraphicsPipelineStateX` is 60. The old "`0x56` = UNKNOWN/Serialize" line in
  SKILL/STATUS is WRONG; `tools/table_map.py --check 0x56` still says UNKNOWN only because that
  tool parses the 83-entry base table. Our `high_slot_hit` answers 86 with `E_NOTIMPL` and leaves
  `*out` untouched; DIAG measured `hr=0x80004001 out=0x0` with `out_arg=r9`.
- **`IMG+0x5707b8c` is a failed create, not a hash lookup (MEASURED, image READ ONLY).**
  Function bounds `IMG+0x5707ad0..0x5707b91`: `test rax,rax; je int3` after
  `IMG+0x5204e60 -> IMG+0x34beb0`. `rsi` is the second argument, used only for `[rsi+8]`;
  tracing back through `IMG+0xcc2520`/`IMG+0x1d962a0` shows it is the previous value of the
  title's global `IMG+0x84dcbf0`, which is overwritten with the create result at `IMG+0xcc3990`.
  A `.text` RIP-relative scan found all 24 references to that global family: only title code and
  init/cleanup write them, never a device create out-parameter. So `rsi=0` is the title's own
  empty global slot, not a PSO handle from our layer. `rcx` at the trap is a tag/key forwarded to
  `IMG+0x501f330`; the "256 buckets / 728 entries" reading of `{0xff,0x2d8}` is UNPROVEN.
- **Causality REFUTED (MEASURED).** In the preserved P-0059 run pid 9932 that actually reached
  the wall: 54 832 `DEV slot=0x56` calls, the last before the trap at line 166417 uses stack
  `0x46128ff...`, while the wall thread (tid 13672, line 166523) has `rsp=0x46122fe...` — a
  different thread stack. Therefore "slot 86 returned NULL immediately before the assert" is
  not true in the only preserved reproduction. The new `RTC_DIAG_PSO_CREATE` runs did not reach
  this wall (pid 15484 -> `0x344196` after 82 723 per-call log lines; pid 27388 ring mode ->
  `0xf2cc4b`; control pid 17308 -> `0x344196`), so no same-run correlation was obtained. Wall
  cause stays UNKNOWN; the fix path in P-0062 is **NOT** executed without a verdict.
- `tools/verify.ps1` -> ALL PASS (`docs/evidence/p-0061/verify.log`). Evidence:
  `docs/evidence/p-0061/` and `docs/evidence/p-0061-diag/`. `RTC_DIAG_PSO_CREATE` (ring buffer,
  default OFF) is a diagnostic only, not in the production stack.

## Stability protocol (P-0053, mandatory for every remaining run)

One launch at a time; hard timeout ≤ 60 s with process-tree kill; commit preflight before launch
and ≥ 10 s cooldown after; no mass DR arming (at most two cold breakpoints); no all-slot/all-thread
DIAG traces; rebuild via `verify.ps1` before a series and log the flag mode in every run. If free
commit is below the threshold or working set grows between runs, REFUSE and stop. The owner
REPORTED a hang and Explorer restart; machine stability outranks sprint progress.

## Flags introduced in P-0044/P-0045/P-0047/P-0048/P-0050/P-0051/P-0059

| Flag | Values | Default | Role |
|---|---|---|---|
| `RTC_DIAG_CRED_TRACE` | `1` | OFF | P-0044 diagnostic: logs each `cred_x` export with return classification; not in the repro stack |
| `RTC_XG_COMPUTER` | `tiling` / `full` / `legacy` | `legacy` | P-0045 gate: 14-slot `XGTextureAddressComputer` table vs the 9-slot A/B object; `tiling` is in the baseline stack, `full` is the P-0051 fix (default OFF), `legacy` is A/B |
| `RTC_DIAG_HASH_TRACE` | `1` | OFF | P-0047 diagnostic: logs hash-table snapshot at the int3 and `GetResourceTiling` outputs; optional `RTC_DIAG_HASH_ENTRY`/`BASE`/`COUNT` RVAs arm DR0/DR2 (timing-sensitive, not in the repro stack) |
| `RTC_XG_TILING_EXACT` | `1` | OFF | P-0048: factual DXGI format bytes + addrlib tile aspect; fixes format 65 but does NOT close the hash wall; A/B via `-XgExact`, not in the production stack |
| `RTC_DIAG_SCATTER_RACE` | `1` | OFF | P-0049 diagnostic: logs each physical map/clear/scatter call with tid/ns/VA spans; `tools/scatter_race.py` finds cross-thread VA+time overlaps; not in the repro stack |
| `RTC_XMEM_SCATTER_LOCK` | `1` | OFF | P-0049 gated A/B: one batch lock around the whole map/clear/scatter export call; 10/10 with and 10/10 without both have zero intermittent guards, so no causal fix is claimed and the flag stays OFF |
| `RTC_DIAG_XG_TRACE` | `1` | OFF | P-0050 diagnostic: one `XG_CALL` line per slot 0..13 of the 14-slot table (name, args, return, header return kind) plus `XG_POISON` for HRESULT-as-UINT64; read once, table trampoline only, not in the repro stack |
| `RTC_XMEM_SCATTER_MIXED` | `1` | OFF | P-0051: a mixed physical-page array is mapped/unmapped per element by the existing loop; default OFF keeps the honest P-0033 refusal. Used with `full` in the 5/5 fix stack |
| `RTC_ALLOC_INFO_FORMAT_EXACT` | `1` | OFF | P-0054: adds factual GDKX bytes for formats 113/114, 116..120, 189..191 to device slot 25 `GetResourceAllocationInfo`; closes `IMG+0x344196` 5/5. Default OFF keeps A/B table |
| `RTC_DEV_CMDLIST_LAYOUT` | `1` | OFF | P-0059: `CreateCommandListX` returns the console-shaped List object (full `d3d12_xs.h` inline region, `put/limits = 0` → out-of-line table); closes `IMG+0x56b69` 7/7 ON. Read once via `OnceLock`; changing it mid-run is unsupported. OFF keeps the old 0x38-byte wrapper |
| `RTC_DIAG_PSO_CREATE` | `1` | OFF | P-0061: lock-free ring of the last 8 returns from device slots 86/57/67/10/62 plus call counts; printed ONCE from the VEH at `IMG+0x5707b8c`. No per-call log line (that variant moved the wall). Diagnostic only; not in the production stack |

The spec's `RTC_CRED_OBJECT` flag was deliberately NOT added: P-0044 measured that no credential
object is implicated. GDKX slot `0x56` is now named `CreatePipelineState` (P-0061, Device2
extension of the same header); the PSO-container path is still untouched because P-0061 refuted
its proposed causality to `IMG+0x5707b8c`.

## Reproduction (REPORTED — the measured flag stack that reaches the wall)

    RTC_FRAMEPACE_X=1 RTC_GFX_DEVICE=real RTC_GFX_VM=precedent RTC_CRED_FACTORY=object \
    RTC_DEV_SLOT85_IMPL=1 RTC_SLOT85_HEAP=section RTC_SLOT85_LAYOUT=swizzle \
    RTC_SLOT85_MSAA=committed RTC_PHYS_MAP_ALIGN=reservation RTC_DEV_ALLOC2=1 \
    RTC_DESC_HEAP_ABI=1 RTC_DESC_HEAP_SKIP_ASSERT=1 RTC_SLOT25_ARGS=1 RTC_DEV_COMMITTED3=1 \
    RTC_SPAN_SKIP_ASSERT=1 RTC_DIAG_CPP_THROW=1 RTC_DEV_COMPUTE_PSO=1 \
    RTC_DEV_COMPUTE_PSO_SUBSTITUTE=0x9568 RTC_DEV_CMDSIG_XLAT=1 RTC_DEV_PAGE_POOL=1 \
    RTC_DEV_SAMPLER_UNBOUNDED=1 RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE=1 \
    RTC_DIAG_ROOT_SIG=1 RTC_DEV_CBV_RAW=1 RTC_TEX_COMPUTER=linear RTC_MAP_PLACEHOLDER=late \
    RTC_APU=2 RTC_APU_XAPU_PIPELINE=1 RTC_APU_ACP_XAPU_BRIDGE=1 RTC_SLOT85_HEAP_CACHE=1 \
    RTC_XG_COMPUTER=tiling

Run through the launcher: `rtc-launcher rtc/config/layer.toml` (or `tools/scratch/bounded_run.ps1`;
`-Frames <n>` sizes the bridge write, `-NoBridge` is the baseline). Logs: `%LOCALAPPDATA%/rtc/logs`
(`substitute.log` is the interesting one) and `%TEMP%/rtc-typed-<pid>.log`.

P-0059 ON stack = the stack above plus `RTC_DEV_CMDLIST_LAYOUT=1`; it reaches `IMG+0x5707b8c`
(7/7). Without the flag the old wrapper is used and the run dies at `IMG+0x56b69` or earlier.

## Next

1. CLOSED (P-0051/P-0054/P-0059): `IMG+0x51fbd71` 6 -> 0, `IMG+0x344196` 7 -> 0, and
   `IMG+0x56b69` 0 in 7/7 ON runs. OPEN: `IMG+0x5707b8c` — the next wall on the ON path. P-0061
   named it as a failed title create (`IMG+0x34beb0`), not a hash lookup, and REFUTED the
   slot-86 NULL-handle hypothesis. Next: find why the title's global slot `IMG+0x84dcbf0` stays
   empty — disassemble/regress the create path `IMG+0x5707ad0` and its object creation, without
   an assert skip. Do NOT implement P-0062 until a measured verdict names the missing object.
   Keep `RTC_DEV_CMDLIST_LAYOUT=1` in the stack while measuring; one bounded run at a time with
   cooldown. E1k stays OPEN; no ≥2 s all-thread survival measured, so no tag is added.
2. W1 (`IMG+0x1712b25`, memset of 2.19 MB to `0x217800`) is NOT reached now. It stays open and
   unmeasured; do not close it from the P-0032 observation.
3. Host commit returns within 5 s of exit (P-0037), with a ~350 MiB/run drift: the `PREFLIGHT`
   line is trustworthy, a reboot is a convenience after ~20 runs, not a prerequisite. `demand` mode
   is measured NOT viable yet (`IMG+0x19f4f58` after `D3D12XboxCreateDevice`).
4. Regression guards per run: `0x1d52fa1` = 0, `0x555e3b1` = 0, `0xf2cc4b` = 0, `0x6eb888` = 0,
   slot 0x85 placed >= 9 and committed 30/30, PAGENUM unaligned = 0.
5. Then E2: present hook, `F` line, p50/p95/p99.
6. Keep every new path default OFF (`RTC_APU_ACP_XAPU_BRIDGE`, `RTC_DIAG_APU_ONESHOT`,
   `RTC_DIAG_FAULT_CTX`, `RTC_DIAG_PAGE_LEDGER`, `RTC_DIAG_SCATTER_RACE`,
   `RTC_XMEM_SCATTER_LOCK`, `RTC_POOL_COMMIT=demand`).
- WALL NATURE (MEASURED, GDKX `d3d12_xs.h`): `D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE` =
  `{ pRootSignature, pPacket/PacketSize, pMetaData/MetaDataSize, PS/VS/GS/ES/HS/LS/FS }`, each shader =
  `D3D12XBOX_DESERIALIZE_SHADER { pGpuInstructions/GpuInstructionsSize, pMetaData/MetaDataSize }`. The
  shader payload is RDNA2 GPU MICROCODE, NOT DXIL. So the console PSO cache is UNUSABLE on a PC GPU
  (NVIDIA Blackwell). The game must RECOMPILE PSOs from DXIL (shaders.rpf) instead of loading this cache.
  This is the core console->PC graphics problem, a major subsystem, not a 1:1 translation. The realistic
  route: intercept shader/PSO creation and rebuild PC PSOs from DXIL (the path VIctory et al. take), or
  find/force the game's DXIL fallback. The RDNA2 cache cannot be forwarded.
- P1b RESULT (MEASURED, typed-log slot histogram, 79038 device calls): the game calls ONLY
  `DeserializeGraphicsPipelineStateX` (slot 57/0x39, 25450x) + slot 0x56 (50468x) and other non-PSO
  slots. P-0061 MEASURED from the Device2 extension of the trusted header that slot 86/`0x56` is
  **`CreatePipelineState`**, so the old "Serialize" label was wrong and the earlier claim that the
  title has no PSO-creation call is no longer supportable. It still NEVER calls
  `CreateGraphicsPipelineState` (slot 10) or `CreateGraphicsPipelineStateX` (slot 60/0x3c), and the
  RDNA2 cache blob still contains no DXIL link. P-0061 also REFUTED the proposed chain from our
  slot-86 failure to `IMG+0x5707b8c`, so no PSO container was added. The DXIL/GFX10 translation
  remains the hard core of P1b.
- PSO CACHE FORMAT (MEASURED, RTC_PSO_DUMP blobs): `D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE` =
  packet(0x184, RDNA2 pipeline config) + meta(0xbc, vertex layout: ASCII POSITION/COLOR/TEXCOORD) +
  per-shader { GpuInstructions (RDNA2 microcode, 0x140-0x200), meta (0x30-0xd0) }. The 16-byte "hash"
  at the end of each shader meta = the EVEN bytes of that shader's microcode (a microcode signature),
  NOT a DXIL hash. There is NO DXIL and NO link to any DXIL shader in the cache. So a cache PSO CANNOT
  be matched to a DXIL shader in shaders.rpf by identifier. The bridge must build PC PSOs from DXIL
  independently (capture DXIL from the DStorage inflate path, compile PC PSOs, return on deserialize).
  This is a full graphics-layer reimplementation (multi-session). The RDNA2 cache is unusable, confirmed.
- DXIL CAPTURE (MEASURED, RTC_DXIL_DUMP): 0 DXIL blobs flow through the DStorage zlib inflate path
  (the "DXIL" magic is NOT anywhere in the 64KB inflate outputs). So shaders.rpf shaders are read
  OUTSIDE our zlib queue (direct ReadFile / MapViewOfFile on the shaders.rpf handle) — the shader
  codec/container is different (UNKNOWN). Capturing DXIL needs a ReadFile hook filtered to the
  shaders.rpf handle. DIAG NOTE: with PSO+DXIL dumps ON the crash moves from 0x80000003@0xf2cc4b to
  0xC0000005 (file I/O in hot paths perturbs timing) -> the wall may be TIMING-SENSITIVE (a race on the
  page buffer), not pure logic. Dumps are default OFF; production runs are unaffected.
- DXIL VIA ReadFile (MEASURED, RTC_DXIL_DUMP + ReadFile hook): ReadFile IS hooked (1 IAT slot) and the
  shaders.rpf handle IS captured, but 0 reads on it contain "DXIL". So shaders.rpf is NOT read via
  ReadFile (memory-mapped / RPF-internal decode in game code). The DXIL is locked inside the
  proprietary RPF container and only materialises after the game's own RPF decompression (no hook point
  we own). CONCLUSION: the clean-room PSO wall requires cracking the RPF shader format AND the cache has
  no DXIL link -> a full graphics-layer reimplementation, the hard core of Xbox->PC. Honest wall.
- REFERENCE (larp @84241f6, GPL, UNTRUSTED, read-only): confirms the shader format = DXBC container whose
  DXIL part carries LLVM bitcode + XDAT table + zlib-compressed GFX10 microcode. larp does NOT use the
  cache or raw DXIL: it TRANSLATES the GFX10 microcode to host HLSL (full RDNA2 ISA translator, gfx10.rs),
  compiles with dxc, and creates PC PSOs via device.CreateGraphicsPipelineState. So the PSO wall == a GFX10
  ISA translator (larp's core, 299 files, GPL). Cannot copy (GPL vs MIT); reimplementing is multi-month.
  The clean-room path to the first frame runs through building a GFX10 translator (or a DXIL-reuse shortcut
  if any shaders' DXIL is host-valid). This is the hard core, confirmed by the owner's reference.
- RPF9 ENCRYPTED (MEASURED): shaders.rpf magic = "RPF9" (0x52504639), entryCount 0x8640, namesLen
  0x8620; entry table (0x40+) and names block (0x86410) are high-entropy / non-ASCII -> the archive is
  ENCRYPTED (GTA V Enhanced / VI RPF9). The game decrypts with its own key. So the clean-room "shader
  reader" step 1 is BLOCKED by RPF9 encryption (a major RE task: crack the cipher+key-derivation, or hook
  the game's internal RPF decode). larp does not parse RPF (it memory-maps like the game). Honest wall.
- SCATTER FIX (MEASURED, from larp xmem contract): `XMemMapPhysicalPagesScatter` with a ZERO page
  array is the console "clear/unmap" operation, NOT an error. Our layer returned FALSE/gle=87 -> the
  title asserted at 0xf2cc4b. Fix (typed_xmem_phys.rs): a zero page -> phys_map::unmap (success); also
  slot 0x39 now writes *out=NULL (larp unknown_pipeline) so the title falls back cleanly. MEASURED:
  0xf2cc4b is GONE; the run moves to a NEW wall IMG+0x6eb888 (int3, eax=0) during cmd-list/audio init
  (before firsttick). The PSO cache was a red herring (title falls back). Next wall: 0x6eb888.
2. Characterise the `IMG+0x1d52fa1` audio worker/job assert (rax=thread id, two 0x40-byte audio objects at
   `IMG+0x5b1b6fe`): job-pool limit vs audio object contract. `RTC_APU_SKIP_ASSERT` is a DIAG only.
3. Then E2: present hook, `F` line, p50/p95/p99 frame metrics.
4. Keep every new path default OFF; re-run `tools/verify.ps1` before each commit.

## Risks (top)

- `RTC_APU=1|2` is a DIAG silent-audio bridge, not audio support: no decode, no reverb, no ACP messages.
  Default OFF. Answering S_OK without a real APU heap is forbidden.
- The slot-80 frame clock (`RTC_FRAMEPACE_X`) is timing emulation; wrong cadence can stall the loop.
- `RTC_DEV_COMPUTE_PSO_SUBSTITUTE` computes garbage if dispatched; DIAG only, RT-only, gone before E5.
- A run that opens a heap over a pool section costs the host that section's commit until reboot; check
  free commit before a series of runs.
- The 32x `0xE06D7363` D3D12Core throws are non-fatal but unexplained (Phase H).
- `RTC_SLOT85_HEAP_CACHE=1` keeps one PC heap per allocation base for the process lifetime (3 per run).
  The heaps are never freed while the cache lives; the replace path releases the old one. Fine for a
  short run, must be revisited if a session ever outlives its pool. `RTC_DIAG_CREATE_LOG` and
  `RTC_DIAG_DESCALLOC` stay OFF and are not part of the repro stack.
- `IMG+0xf2cc4b` recurred once in 10 P-0045 runs (run 4, 6 events) though P-0034 had it 0 in 5/5.
  It is INTERMITTENT historically, not a regression of that fix (no sentinel executes in any of the
  10); keep it in the per-run regression guard. P-0049 did not reproduce it in 20 current-stack runs
  (10 lock ON, 10 lock OFF) and measured no cross-thread VA/time overlap in 2 DIAG runs; its cause is
  UNKNOWN and the lock is not claimed as a fix.
- The baseline `tiling` table still logs 2 `grade=HYPOTHESIS` format-65 cases per run; `full` has
  0 (factual format bytes). Tiling values are derived from tile bytes/element count, not proven
  against a real GDKX implementation; visual correctness is not claimed.
- `RTC_XG_COMPUTER=legacy` is an A/B switch, but the exact P-0044 sentinel byte is not bit-reproducible
  after adding the second static vtable; it only proves the 9-slot path still fails honestly.
- P-0046 regression was not identical 3/3: 2/3 `IMG+0x51fbd71`, 1/3 `IMG+0x25a087d` with a 45 s
  launcher timeout. The alternate wall is an AV at `rcx=0` on a PSO/root-signature thread; no ≥2 s
  all-thread survival was measured, so E1k stays open.
- Host instability during the P-0050 session: the owner REPORTED a hang and an Explorer restart at
  about 05:25; Explorer was running again and no `rtc-launcher`/game process remained when checked.
  Cause UNKNOWN (only static reads had run at that point). Do not run concurrent launches or
  DR-arm-all-threads diagnostics; use one run at a time with a timeout and check for stale processes.
- After the P-0051 fix the endpoint is not bit-reproducible: 3/5 `IMG+0x344196` int3, 2/5
  `IMG+0x56b69` handled AV; one run exited 4 with fewer placed resources. All guards stayed 0.
  These are new walls, not E1k; do not report them as closed or as regressions without disassembly.