# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | ~90% (est.) |
| P1b PSO path | PC PSOs from DXIL (console cache is RDNA2 microcode) | PSOs created, no 0xf2cc4b | 0% |
| P2 Present (E2) | Present hook, `F` line, p50/p95/p99 | frame log with metrics | 0% |
| P3 Audio | Real APU/DSP decode (replace silent bridge) | audible output, no assert | 0% |
| P4 Picture | Fixed 1440p, DRS off, real RT passes | correct image, delta-time stable | 0% |
| P5 Performance | DLSS SR + Frame-Gen + Reflex, memory budget | ≥ target fps, VRAM headroom ≥ 1 GiB | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Survive the first tick on all threads. Two walls closed on the way: the audio one-shot init re-entry
assert `IMG+0x1d52fa1` (P-0032: our slot 0x85 passed console create states 0x3/0x6 to PC
`CreatePlacedResource`) and the scatter wall `IMG+0xf2cc4b` (P-0034: our placeholder bookkeeping
left cleared pages `MEM_FREE` and could not split the last page of a large placeholder). Both are
0 events in 5/5 runs; every scatter now returns 1. Descriptor wall `IMG+0x6eb888` CLOSED in P-0042
  (6 -> 0 in 8/8 runs, placed 7 -> 9, committed 30/30): it was a descriptor-range builder handed NULL
  by a create whose cached heap had been recycled after our own release. The sentinel execute fault
  at `0xffffffff00000001` was CLOSED in P-0045 (5/5 final runs): it was a 9-slot table handed to a
  title calling slot 10 of `XGTextureAddressComputer`, not a credential blob. Current wall
  (MEASURED, P-0045): int3 `UEF at=IMG+0x51fbd71` in a hash-table slot scan. The W1 memset
  (`IMG+0x1712b25`) is not reached any more and stays open. Descriptor heap walls
  `0x555e3b1`/`rip=0` stay gone.
  P-0047/P-0048 kept the terminal int3 at `IMG+0x51fbd71` open (exact tiling removed the
  format-65 guesses but did not close it). P-0049 measured the historical intermittent scatter
  failures as NOT reproduced: 20 production runs (10 with the gated batch lock, 10 without) had
  `0xf2cc4b` 0/20 and alternate AV `0x25a087d` 0/20; 2 DIAG runs found 0 cross-thread VA+time
  overlaps. No causal fix is claimed and the lock stays default OFF.
  P-0050 measured that the hash int3 is a false return from `IMG+0x3441f0` caused by our
  `XG_PACKED_MIP_DESC` (`standard=9 packed=0` on a 9-mip texture; the consumer rejects >= 7), not
  by the title's `rcx+0xc` bit. P-0051 closed that wall (6 -> 0 in 5/5) with the opt-in
  `RTC_XG_COMPUTER=full` contract fix and `RTC_XMEM_SCATTER_MIXED=1` for the mixed page arrays
  exposed by the deeper run. New endpoints `IMG+0x344196` (3/5) and `IMG+0x56b69` (2/5) are
  recorded; E1k is still OPEN.
  P-0053 named both statically: `0x344196` is a 32-bit size assert on device slot 25
  `GetResourceAllocationInfo`, and `0x56b69` writes through a list cursor equal to `-1`.
  P-0054 measured format 118 (`D16_UNORM_S8_UINT`) returning `u64::MAX` from slot 25 and closed
  `0x344196` 7 -> 0 in 5/5 bounded runs with `RTC_ALLOC_INFO_FORMAT_EXACT=1`. `0x56b69` remains
  open (10 handled AV events/run, writer UNKNOWN); E1k still OPEN.
  P-0059 closed `0x56b69` (0 in 7/7 ON runs): the list handle now carries the full console
  inline state from `d3d12_xs.h` (`m_Putter` +0x18, `m_cpuState` +0x140, root packet headers
  +0x144/+0x344, PSO shadow +0x544) with `put/limits = 0`, so every command takes the
  out-of-line table (slot 14 `Dispatch` measured). New wall: `IMG+0x5707b8c`, a title
  null-lookup assert with no proxy frame (cause UNKNOWN). E1k still OPEN.
  P-0061 named device slot `0x56` = `CreatePipelineState` from the trusted Device2 header, but
  REFUTED the proposed chain to this wall: the trap is a failed title create keyed by its own
  global, and the last slot-86 calls in the preserved wall log were on another thread. P-0062's
  PSO container is therefore NOT implemented; the wall and E1k stay OPEN.
Rollback: drop the last flag. GATE: `E1K firsttick` + ≥ 2 s survival, all threads.

## P2 — Present (E2)
Present hook and honest frame metrics (p50/p95/p99). GATE: a frame log with the three buckets.
Rollback: disable the present flag.

## P3 — Audio
Replace the DIAG silent bridge with real APU/DSP decode. GATE: audible output, no worker assert.
Rollback: `RTC_APU` OFF (honest E_NOTIMPL).

## P4 — Picture
Fixed internal 1440p, DRS off, verify which RT passes are real. GATE: correct image + stable game speed.
Rollback: disable the offending pass.

## P5 — Performance
Live DLSS SR modes/prests, Frame-Gen ladder (2x→4x→6x→Dynamic), Reflex, VRAM budget.
GATE: target fps with ≥ 1 GiB VRAM headroom, no new artifacts. Rollback: previous multiplier/preset.