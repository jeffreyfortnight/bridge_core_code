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

## C++ migration track (R0-R6) — owner mandate

Production stays Rust until the R4 gate. R0 is additive and does not enter the production stack;
R1-R4 must not run interleaved with an E1k measurement (the rewrite would confound the guards).
P1b/P3/P4/P5 are implemented in R5, on C++.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| R0 Scaffold | CMake/Ninja/MSVC, `core/`, `tests/check.h`, MASM trampolines, CI job, gate step | `tools/verify.ps1` ALL PASS incl. ctest | 100% (12 tests; `docs/evidence/r0/verify.log`) |
| R1 Loader | `loader/` (inject, crash, proxy_bridge, sha256 identity); IAT dispatch stays in R2 | 3/3 bounded runs, guards identical to the oracle | 100% (MEASURED `docs/evidence/r1/gate-summary.md`: wall `IMG+0x2474606`, 11/11 guards 0, `placed=226`, `committed=473`; `bridge_launcher` + `-CppLauncher`; 22 C++ tests, verify ALL PASS `docs/evidence/r1/verify-gate.log`) |
| R2 Proxy | abi/runtime/codegen + 7 DLLs | refdiff dispatch parity, `check` 0 missing, 3/3 guards | foundation (MEASURED ctest refdiff: export tables + slot metadata identical to the Rust oracle on 7/7 modules; `proxy/codegen_main.cpp` mirrors `build.rs`, `proxy/runtime.*`+`proxy/typed_common.*` ported, handler bodies still scaffold stubs pending per-module ports) |
| R3 HLE/GPU | xmem/audio/dstorage/device/heap/fence contracts | 3/3 guards + wall identical, contract tests green | 0% |
| R4 Flip | C++ production default, Rust oracle removed | 5/5 C++ production runs, guards stable | 0% |
| R5 GPU/shader/formats | GFX10→IR→DXIL, bcpack/xma; E1k/J2 continue on C++ | wall movement, first frame | 0% |
| R6 Tools | disasm/pe_rva/table_map/flag_lint → C++ | tools parity vs Python outputs | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Thirteen walls are closed on the way (one line each in HISTORY.md; P-0027..P-0059, B3/B4, C2, D4a);
their gates are production defaults since C3/C5/D4a. The gate is measurable since A1 (`t_ms` on
firsttick/VEH/UEF, `survival_ms`/`e1k` in the runner).
Current endpoint: `IMG+0x2474606`, an abort after an earlier PC device loss
`DXGI_ERROR_INVALID_CALL (0x887a0001)`. J1 found no invalid forwarded call; J2 named the first
direct call failure (`ID3D12Resource::Map`, `0x80070057`, on the D4a committed-fallback textures)
but did not prove it caused the removal. J3a refuted submit-level causality for the forwarded
PC queue (`execs:[(empty)]` in 5/5 runs); the next measurement is J3b (gated Map staging), then
R1 — see `docs/STATUS.md`.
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