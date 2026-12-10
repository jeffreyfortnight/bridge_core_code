# ROADMAP — bridge_core_2

North star (owner): the game runs at the best resolution, best picture, best frame rate. Gates are
mandatory; do not skip a phase. Each phase: record in HISTORY, update STATUS, bump the % below, tag.

Progress is honest: a phase is at 100% only when its gate is MEASURED here, not REPORTED.

| Phase | Goal | Gate (MEASURED) | Progress |
|---|---|---|---|
| P0 Foundation | Reconstructed, builds, tests, check | `tools/verify.ps1` ALL PASS | 100% |
| P1 First frame (E1k) | Image lives ≥ 2 s past `E1K firsttick` | marker + 2 s survival, all threads | E1k OPEN; 16 walls closed (J8's 2474606 returned on a new path post-J9g; E6 closed the reopened scatter wall on the current stack); PC device loss `0x887a0001` is the root symptom; exact fault source UNKNOWN |
| P1b PSO path | Own clean-room GFX10→DXIL translator (`rtc-shader`), descriptor staging, real submit | P1b.0..5 gates below | 0% — unblocked, own MIT path; no GPL vendoring (D1=NO) |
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

## P1b — clean-room translator (D1 closed 2026-12-10: MIT, own code)

D1 = NO: the owner wants his own project with no foreign names. No GPL vendoring, no reference code,
question closed. The honest price, stated once: the menu takes **weeks of sessions, not days**.
The path is engineered, not magic: public AMD RDNA2 ISA for opcode semantics, public Microsoft DXIL
spec and open validator hash for emission, and our own measured captures. Primary-source URLs are in
`docs/PROVENANCE.md`; the GPL reference is facts-only DATA per AGENTS §7.

Architecture (ours): new std-only crate `proxy/crates/rtc-shader` (offline, like the rest of proxy):

```
containers in the title's exe (read-only)
  -> container parser (our measured format facts)
  -> GFX10/RDNA2 disassembler (public AMD ISA)
  -> our SSA IR -> lowering/optimisation
  -> DXIL emitter (public Microsoft spec) -> validator hash
  -> PC PSO through our device layer -> scoped cache: sha256(bytes) + translator version
```

Rules: translation runs cold/worker-side, zero-alloc hot path untouched; an unknown opcode is an
honest create failure with logged arguments, never garbage; every translated shader is cached;
wave32 matches NVIDIA warp32 natively (optimisation for the owner's hardware from day one); target
SM6.6+, RT intrinsics in P4. The IR keeps the door open for SPIR-V/SM7 when it ships (REPORTED
Microsoft direction); this is our advantage over a direct-DXIL emitter. Our edge over the reference:
scoped cache and per-opcode golden vectors from public docs from day one, measured 5/5 gates per
shader family, and a strict zero-alloc ABI path — not catching up, engineering cleaner.

| Sub-gate | Work | Gate (MEASURED) | % |
|---|---|---|---|
| P1b.0 | Census + disassembler: offline tool, containers from the exe, golden opcode vectors from AMD docs | N shaders parsed, 0 unknown opcodes in the compute subset | 0% |
| P1b.1 | Compute subset IR→DXIL; first **real** compute PSO instead of `0x9568` | DXIL validator pass + first clean in-game dispatch, guards stable; substitute removed for covered shaders | 0% |
| P1b.2 | Descriptor staging: console shadow heaps + bind translation (J8 readback) | real UAV creates, J8 wall does not return 5/5 | 0% |
| P1b.3 | `ExecuteCommandLists2X` -> PC submit + token fence (contract measured in J4b) | `1d52fa1=0`, placed stable, exec ring non-empty — the title really submits lists | 0% |
| P1b.4 | Graphics PSO + PresentX hook (merges with E2) | first honest frame, `F` line p50/p95/p99, no fake clear | 0% |
| P1b.5 | Real main-menu screenshot (owner proof), input-poke welcome | screenshot + 5/5 stable runs before the menu | 0% |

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