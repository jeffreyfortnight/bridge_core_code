# PROVENANCE — third-party facts used by the C++ port

Scope: the C++ migration track (R0-R6, `docs/ROADMAP.md`). Facts and ABI contracts are not
copyrightable expression; no line of code from the reference is copied or adapted.

## Reference under study

- `github.com/larpcity/larpcity-neo` — REPORTED by the owner's specification: C++23,
  GPL-3.0-or-later, hybrid (GPU/shader still Rust at the referenced commit). Cloned 2026-12-09
  into the git-ignored quarantine `quarantine/larpcity-neo-2026-12-09/` at fixed commit
  `f266312` (submodule `third_party/larp` at `06c7b857`) for a read-only review; **never built
  or executed here**, and the submodule's foreign `AGENTS.md` was neutralized on ingest (renamed
  to `AGENTS.md.neutralized`). Nothing in this repository was derived from its files.
- The reference actually read earlier by this project: `gamingwithhomie/larp` @ `84241f6`
  (GPL-3.0-or-later, read-only), per `SKILL.md` §1. Contracts and patterns only.
- Facts taken (not expression): the measured ABI contracts already recorded in `SKILL.md`/evidence
  (device-table slot numbering, slot-85 heap cache, fence mirror, the `0xffffffff00000000` unbound
  descriptor constant, list layouts); architectural patterns: hook tables to break dependency
  cycles, generated export/thunk tables, SPSC log ring, bump arena + zero-alloc guard, flat/interval
  container layout, MASM trampolines for IAT hooks.
- Written independently here: every C++/MASM/CMake file. Algorithms follow the public Win64 ABI,
  FIPS 180-4, and this project's own Rust code (`rtc/`, MIT) which is frozen as the differential
  oracle for R0-R4.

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
