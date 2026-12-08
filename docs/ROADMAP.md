# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | E1k OPEN; 13 walls closed; PC device loss `0x887a0001` is the root symptom; exact fault source UNKNOWN |
| P1b PSO path | PC PSOs from a GFX10 ISA translator + colour-twin path for console DS\|UAV textures (PRECEDENT larp; not needed for E1k) | PC PSOs from translated microcode, twin writes/copies, first frame | 0% |
| P2 Present (E2) | Present hook, `F` line, p50/p95/p99 | frame log with metrics | 0% |
| P3 Audio | Real APU/DSP decode (replace silent bridge) | audible output, no assert | 0% |
| P4 Picture | Fixed 1440p, DRS off, real RT passes | correct image, delta-time stable | 0% |
| P5 Performance | DLSS SR + Frame-Gen + Reflex, memory budget | ≥ target fps, VRAM headroom ≥ 1 GiB | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Thirteen walls are closed on the way (see HISTORY.md): `rip=0` (P-0027), `0x555e3b1` (P-0028),
`0x1d52fa1` (P-0032), `0xf2cc4b` (P-0034), `0x6eb888` (P-0042), the sentinel `0xffffffff00000001`
(P-0045), `0x51fbd71` (P-0051), `0x344196` (P-0054), `0x56b69` (P-0059), plus `0x5707b8c`,
`0xabfe1b` and `0x14a6390`; their gates are production defaults since C3/C5/D4a.
The gate is measurable since A1 (`t_ms` on firsttick/VEH/UEF, `survival_ms`/`e1k` in the runner);
the current endpoint is `IMG+0x2474606` (`call [IMG+0x67939c8]; int3`): F1 MAP-resolved slot 12 to
our `fence_get_gpu_address`, F2 traced `-1` from the poller, G1/G2 captured the compared value at
branch A (`rdx=-1`, mirror, `[rdi]=-1`) before the abort reporter. G3's default-OFF monotonic gate
removes branch A (DR armed, zero hits) but the same int3 now comes through
`IMG+0x4e9b68d <- IMG+0xba37bd` with `DXGI_ERROR_DEVICE_REMOVED (0x887a0005)`. H1 reframed both as
downstream of an earlier PC device loss and measured the real reason `DXGI_ERROR_INVALID_CALL
(0x887a0001)`; H2 caught the first transition ~24 s after firsttick with a substitute-PSO burst
before firsttick and a D4a committed fallback ~10 s before loss, but did not prove which call
caused the loss. E1k stays OPEN — STATUS.md.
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