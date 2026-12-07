# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | ~75% (est.) |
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
0 events in 5/5 runs; every scatter now returns 1. Current wall (MEASURED, P-0038/P-0039): the
process dies on an execute fault at `0xffffffff00000001` (the title's "unbound descriptor" sentinel
used as a call target) after 6 `IMG+0x6eb888` asserts. The assert is a descriptor-range builder
handed NULL by a create that failed at device slot 0x85; the heap-budget cause of the first burst is
fixed behind `RTC_SLOT85_HEAP_CACHE=1` (default OFF) but the wall does not close — a second create
site retries 61 times with the unbound sentinel. The W1 memset (`IMG+0x1712b25`) is not reached any
more and stays open. Descriptor heap walls `0x555e3b1`/`rip=0` stay gone.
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