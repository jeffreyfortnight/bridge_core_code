# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | E1k OPEN; 16 walls closed (J8's 2474606 returned on a new path post-J9g; E6 closed the reopened scatter wall on the current stack); PC device loss `0x887a0001` is the root symptom; exact fault source UNKNOWN |
| P1b PSO path | PC PSOs from a GFX10 ISA translator + colour-twin path for console DS\|UAV textures (PRECEDENT larp; not needed for E1k) | PC PSOs from translated microcode, twin writes/copies, first frame | 0% — decomposed below (P1b-1..5), blocked on the owner's D1 licence decision |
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
| R0 Scaffold | CMake/Ninja/MSVC, `core/`, `tests/check.h`, MASM trampolines, CI job, gate step | `tools/verify.ps1` ALL PASS incl. ctest | 100% (12 tests at gate time; the log is retired by the S3 evidence policy — reproduce with `tools/verify.ps1`) |
| R1 Loader | `loader/` (inject, crash, proxy_bridge, sha256 identity); IAT dispatch stays in R2 | 3/3 bounded runs, guards identical to the oracle | 100% (MEASURED `docs/evidence/r1/gate-summary.md`: wall `IMG+0x2474606`, 11/11 guards 0, `placed=226`, `committed=473`; `bridge_launcher` + `-CppLauncher`; 22 C++ tests at gate time (201 by 2026-12-09), verify ALL PASS — run log retired by the S3 evidence policy, gate summary kept) |
| R2 Proxy | abi/runtime/codegen + 7 DLLs | refdiff dispatch parity, `check` 0 missing, 3/3 guards | handlers ported module by module (MEASURED 201 ctest checks 2026-12-09; refdiff parity 7/7); gfx_x DLL typed entries still scaffold, devwrap port parked at `d8bc1ee` (tag `archive/r2-devwrap`, branch deleted by S1) — R2 frozen until E1k passes on Rust |
| R3 HLE/GPU | xmem/audio/dstorage/device/heap/fence contracts | 3/3 guards + wall identical, contract tests green | 0% |
| R4 Flip | C++ production default, Rust oracle removed | 5/5 C++ production runs, guards stable | 0% |
| R5 GPU/shader/formats | GFX10→IR→DXIL, bcpack/xma; E1k/J2 continue on C++ | wall movement, first frame | 0% |
| R6 Tools | disasm/pe_rva/table_map/flag_lint → C++ | tools parity vs Python outputs | 0% |

## P0 — Foundation (DONE)
Reconstruct the flat snapshot into `rtc/` + `proxy/`; green build/test/check. Rollback: git.
GATE PASSED 2026-12-06: `tools/verify.ps1` ALL PASS (MEASURED).

## P1 — First frame (E1k) — current
Sixteen walls are closed on the way (one line each in HISTORY.md; P-0027..P-0059, B3/B4, C2, D4a,
J8, J9g, E6); their gates are production defaults except E6, which closed by disappearance with
no code change. The gate is measurable since A1 (`t_ms` on
firsttick/VEH/UEF, `survival_ms`/`e1k` in the runner).
Current endpoint: `IMG+0x2474606` again, an abort after PC device loss
`DXGI_ERROR_INVALID_CALL (0x887a0001)` ~41 s in, on the post-J9g path (J8 closed the original
UAV-ordering loss; J9g closed the 501f808 null dispatch via section-heap reuse). Closed
verdicts J1-J4/J4b/J7 and the J9h refutations (view descs, null/buffer SRV skips, placed
clear, heap capacity, direct resource calls) stand — do not re-run them. The next step is
STATUS.md §Next. Rollback: drop the last flag. GATE: `E1K firsttick` + ≥ 2 s survival, all threads.

## P1b — PSO path (decomposed 2026-12-10)

The honest position: a clean-room GFX10->DXIL translator is a multi-session subsystem (the reference
spent most of its code there). The fast path to a picture is **vendoring the reference translator**
(`larp-shader` + `larp-pipeline`, Rust) as dependencies of our Rust proxy. That is legal only if this
project's licence moves MIT -> **GPL-3.0-or-later**. It is the owner's decision (D1); nothing starts
before an explicit yes. Our architecture already helps: production is Rust, so there is no C++/Rust
FFI seam like the reference's.

| Sub-gate | Work | Gate (MEASURED) | % |
|---|---|---|---|
| P1b-1 Licence + vendoring | LICENSE GPL-3.0-or-later, quarantine clone `larpcity-neo-full@30c1118` + submodule, vendored crate closure + offline source replacement, toolchain 1.98.1 | offline `cargo build`, licence/provenance files updated | 0% |
| P1b-2 Honest compute PSO | kill the `0x9568` substitute: real compute PSO from the translated container, pipeline cache in `%LOCALAPPDATA%/rtc/cache` | first dispatch produces correct output | 0% |
| P1b-3 Graphics PSO container | device slot 86 `CreatePipelineState` (currently unimplemented) | first graphics PSO accepted by the PC runtime | 0% |
| P1b-4 Descriptor staging | console shadow heaps -> PC bind translation; retires the J8 zeroed-UAV debt | in-game views bind and read back correctly | 0% |
| P1b-5 ExecuteCommandLists2X | PC submit + token fence **with real list contents** (J4b proved the token was never the blocker) | no guard revival, first frame | 0% |

If the answer is no, P1b stays clean-room and the menu is **weeks, not days** — say that plainly.

### Principles where this project must stay ahead of the reference
Measured 5/5 gates instead of "pending" patches; a bounded runner with a machine-pressure preflight
(the reference has none — its users hit OOM reboots blind); a zero-alloc hot-path gate; section-heap
reuse plus an ordered teardown instead of release-by-refs; honest ABI failure instead of fake `S_OK`;
`doc_lint`/`flag_lint` as gate steps. Unique P5 goal: survive a long session **without a reboot**
(the whole-section commit charge that forces reboots elsewhere is REPORTED lowtide-vi; our charge
accounting plus teardown is a chance to do better).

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