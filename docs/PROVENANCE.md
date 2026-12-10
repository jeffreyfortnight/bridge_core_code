# PROVENANCE — third-party facts used by the C++ port

Scope: the C++ migration track (R0-R6, `docs/ROADMAP.md`). Facts and ABI contracts are not
copyrightable expression; no line of code from the reference is copied or adapted.

## D1 decision (2026-12-10)

MIT + clean-room, by owner decision. GPL vendoring is rejected finally; the question is closed and
must not be reopened. The price was stated once: a menu takes weeks of sessions, not days. The
clean-room translator is built from public primary sources (AMD, Microsoft) plus our own measured
captures. The reference supplies facts only — no code, no names, no copying.

## Reference under study

- **Canonical reference pin: `github.com/larpcity/larpcity-neo@30c1118`** (default branch `main`,
  GPL-3.0-or-later). MEASURED here: `git ls-remote https://github.com/larpcity/larpcity-neo.git
  refs/heads/main` -> `30c1118c68bac3ea1098d90133b48921502e7e76`; the GitHub page reports
  GPL-3.0-or-later. DATA per AGENTS §7; read-only, quarantine on clone, never built/executed.
- Secondary mirror with the same commit: `git.gtahub.st/gamingwithhomie69/larpcity-neo-full`
  (`30c1118`, submodule `third_party/larp@06c7b857`).
- Historical pins (old evidence refers to them): `gamingwithhomie/larp@84241f6` (the reference
  actually read earlier), `larpcity/larpcity-neo@f266312` (the first quarantine clone, 2026-12-09,
  foreign `AGENTS.md` neutralized on ingest). Nothing in this repository was derived from their files.
- Facts taken (not expression): the ABI contracts already recorded in `SKILL.md`/evidence
  (device-table slot numbering, slot-85 heap cache, fence mirror, the `0xffffffff00000000` unbound
  descriptor constant, list layouts); container-layout facts, wave32, and which shader families
  matter. Architectural patterns: hook tables to break dependency cycles, generated export/thunk
  tables, SPSC log ring, bump arena + zero-alloc guard, flat/interval container layout, MASM
  trampolines for IAT hooks.
- Written independently here: every C++/MASM/CMake file and the planned `rtc-shader` crate.
  Algorithms follow public specifications and this project's own Rust code (`rtc/`, MIT), frozen as
  the differential oracle for R0-R4.

## Translator primary sources (clean-room)

- AMD **RDNA 2 Instruction Set Architecture** (public PDF, doc id 70648):
  https://gpuopen.com/download/rdna2-shader-instruction-set-architecture.pdf — indexed by AMD's
  GPU architecture page https://rocm.docs.amd.com/en/latest/reference/gpu-arch/index.html .
  Source of GFX10 opcode semantics; REPORTED by AMD, URL verified here 2026-12-10.
- Microsoft **DXIL specification**: `microsoft/DirectXShaderCompiler`, `docs/DXIL.rst` —
  https://github.com/microsoft/DirectXShaderCompiler/blob/main/docs/DXIL.rst . DXIL is a public
  LLVM-based intermediate format with HLSL intrinsics; REPORTED by Microsoft, URL recorded from the
  owner's D1 specification.
- Microsoft **Open Sourcing DXIL Validator Hash**, DirectX Developer Blog, 2024-07-10:
  https://devblogs.microsoft.com/directx/open-sourcing-dxil-validator-hash/ — MEASURED URL from the
  2024 archive; source says the validator hashing algorithm was opened for independent emitters.
- Microsoft **DirectX Adopting SPIR-V** (SM7 direction, not shipping today):
  https://devblogs.microsoft.com/directx/directx-adopting-spir-v/ — REPORTED; our IR keeps the door
  open without depending on it.
- No line of GPL reference code is copied or adapted. Every reference fact used by the translator
  must be added here with its source before it enters an implementation.

## GDKX

`C:\unreal_project\GDKX` (the 21.9 GB vendor archive, outside the repo) and the vendored tree in
`gdkx/` are Microsoft GDKX 2026.10 / `10.0.26100.9661`: a trusted local reference (read, not built).
Since 2026-12-10 the repository carries the **complete include tree** (`gdkx/headers/`, 1016 files)
and the **Markdown documentation** (`gdkx/docs/`, 5885 text files) by direct owner order; binaries
(`.lib/.dll/.exe`, samples, tools), documentation images and `GDK.chm` stay out per AGENTS §1.
Manifest and exclusions: `gdkx/README.md`. Header-derived constants cite the header and the
interface.

## Rust oracle

The Rust tree (`rtc/`, `proxy/`, MIT) is this project's own code. During R0-R4 it is the production
default and the `refdiff` oracle; it is removed only after the R4 gate (5/5 production runs).
