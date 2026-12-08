# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | E1k OPEN; 11 walls closed (2 behind default-OFF gates); gate measurable |
| P1b PSO path | PC PSOs from a GFX10 ISA translator (console cache = RDNA2 microcode, unusable; shaders.rpf = RPF9 encrypted) | PC PSOs created from translated microcode, first frame | 0% |
| P2 Present (E2) | Present hook, `F` line, p50/p95/p99 | frame log with metrics | 0% |
| P3 Audio | Real APU/DSP decode (replace silent bridge) | audible output, no assert | 0% |
| P4 Picture | Fixed 1440p, DRS off, real RT passes | correct image, delta-time stable | 0% |
| P5 Performance | DLSS SR + Frame-Gen + Reflex, memory budget | ≥ target fps, VRAM headroom ≥ 1 GiB | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Eleven walls are closed on the way (see HISTORY.md): `rip=0` (P-0027), `0x555e3b1` (P-0028),
`0x1d52fa1` (P-0032), `0xf2cc4b` (P-0034), `0x6eb888` (P-0042), the sentinel `0xffffffff00000001`
(P-0045), `0x51fbd71` (P-0051), `0x344196` (P-0054), `0x56b69` (P-0059), plus `0x5707b8c` and
`0xabfe1b` closed only behind default-OFF A/B gates (B3/B4, not promoted).
The gate is measurable since A1 (`t_ms` on firsttick/VEH/UEF, `survival_ms`/`e1k` in the runner);
the current endpoint is a failed-create `int3` at `IMG+0x14a6390` — STATUS.md.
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