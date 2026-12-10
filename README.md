<!-- STATS:START (tools/stats.py) -->
*Clean LOC: 62,843 in 205 tracked source files (incl. 2,858 test lines), excluding vendored `gdkx/` and `docs/evidence/`. Breakwalls closed: 15 (`docs/HISTORY.md`). Phase, wall and percentages: `docs/STATUS.md` and `docs/ROADMAP.md` — the only sources. Regenerate: `python tools/stats.py`.*
<!-- STATS:END -->

# bridge_core_2

Offline Rust compatibility layer that lets a read-only console-profile Windows PE image run in place,
without copying or modifying it. The image is a console (Xbox Series X) build; the layer translates the
console GPU/audio/memory ABI to the PC D3D12 / Win32 runtime and observes the image through IAT hooks.

Goal (owner): the game runs at the best resolution, best picture, best frame rate. Nothing may cost
picture quality or sound; every shim is an ABI translation or a diagnostic, default OFF.

## Layout

    AGENTS.md              operating contract (rules, boundaries, work loop, security)
    README.md              this file
    CMakeLists.txt         C++ scaffold (R0): core/, loader/, tests/
    CMakePresets.json      msvc-release preset (Ninja + MSVC, build/ in-repo)
    build/                 C++ build tree (git-ignored)
    core/                  C++ foundation: base, arena/zero-alloc gate, ring, maps, sha256
    loader/                C++ loader track (R1): inject/crash/proxy_bridge + MASM IAT trampolines
    tests/                 C++ check harness (check.h, unit tests, trampoline probe)
    SKILL.md               accumulated method/contracts/knowledge (not status)
    docs/STATUS.md         single source of truth: phase, current wall, reproduction, next
    docs/ROADMAP.md        phases, gates, progress %
    docs/HISTORY.md        one line per closed wall
    docs/FLAGS.md          flag registry (classes, values, linted by tools/flag_lint.py)
    docs/evidence/         per-run/per-wall evidence (committed; .gitignore has a negation for *.log)
    rtc/                   launcher + layer workspace (in-process IAT hooks, frame/crash log)
    rtc/config/            layer.toml (real target) and layer.example.toml (neutral starter)
    proxy/                 proxy-DLL workspace: one source tree, seven modules
    proxy/exports/*.txt    data-only export lists and return policy (grammar in rtc-proxy build.rs)
    proxy/modules.toml     module -> proxy DLL name map
    gdkx/                  vendored Microsoft GDKX 2026.10: complete include tree (headers/) and
                           Markdown documentation (docs/); read-only reference, never built
                           (manifest gdkx/README.md, rules AGENTS.md §7)
    tools/verify.ps1       the gate: build + test + check, stops at first failure
    tools/vcvars.ps1       imports the MSVC x64 environment for the C++ track
    tools/table_map.py     console device function table from the header (139 slots)
    tools/scratch/         standalone diagnostic probes and bounded_run.ps1 (not part of any crate)

Module `cred_x` (DLL `xcrdapi.dll`) is a historical misnomer: the module really implements DStorage
(the console streaming/queue ABI), not credentials. The name stays because evidence, export lists and
the launcher config all reference it.

## Toolchain
Production (until the R4 flip): rustc/cargo 1.98.0, target `x86_64-pc-windows-msvc`,
`[net] offline = true`, static CRT (`rtc/rust-toolchain.toml`, `proxy/rust-toolchain.toml`,
`.cargo/config.toml` in each workspace).
C++ track (R0+): MSVC 14.44+ (v19.44), CMake 3.28+/Ninja, MASM; offline, Windows SDK only.
`docs/PROVENANCE.md` records what the GPL reference contributes (facts, not code).

## Build and test (definition of done)

    powershell -NoProfile -File tools/verify.ps1

Runs `rtc` build+test, the seven `proxy` module tests, the proxy DLL build, `check --exe <image>`,
`tools/flag_lint.py`, and (since R0) the C++ scaffold: `tools/vcvars.ps1`, `cmake --preset
msvc-release`, build, `ctest`. `-SkipCheck` drops the image step (CI without the target image).
Every new control is an env flag, default OFF; the registry is `docs/FLAGS.md`.

## Status
`docs/STATUS.md` is the single source of truth for the phase, the current wall, the reproduction
stack and the next action. Nothing about the current state is duplicated here.

## License
MIT.