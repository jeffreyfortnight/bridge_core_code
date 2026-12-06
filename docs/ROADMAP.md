# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | ~70% (est.) |
| P1b PSO path | PC PSOs from DXIL (console cache is RDNA2 microcode) | PSOs created, no 0xf2cc4b | 0% |
| P2 Present (E2) | Present hook, `F` line, p50/p95/p99 | frame log with metrics | 0% |
| P3 Audio | Real APU/DSP decode (replace silent bridge) | audible output, no assert | 0% |
| P4 Picture | Fixed 1440p, DRS off, real RT passes | correct image, delta-time stable | 0% |
| P5 Performance | DLSS SR + Frame-Gen + Reflex, memory budget | ≥ target fps, VRAM headroom ≥ 1 GiB | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Survive the first tick on all threads. Current wall (MEASURED, P-0032): the audio one-shot init
re-entry assert at `IMG+0x1d52fa1` is CLOSED — it fired because our `slot 0x85
CreatePlacedResourceX` passed the title's console create state `0x3`/`0x6` to PC
`CreatePlacedResource`, which answers `E_INVALIDARG` for every texture. Creating in COMMON and
sending unplaceable textures to the committed pool removed it in 5/5 runs (6 -> 0 events), with no
skip-assert and no image patch. The process now dies further inside the same init: `IMG+0xf2cc4b`
(all-zero physical page array, 3 of 5 runs) or a `memset` of 2.19 MB to `0x217800`
(`IMG+0x1712b25`, a size used as a pointer, 1 run). Descriptor walls stay gone.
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