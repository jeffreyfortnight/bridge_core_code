# bridge_core_2

Offline Rust compatibility layer that lets a read-only console-profile Windows PE image run in place,
without copying or modifying it. The image is a console (Xbox Series X) build; the layer translates the
console GPU/audio/memory ABI to the PC D3D12 / Win32 runtime and observes the image through IAT hooks.

Goal (owner): the game runs at the best resolution, best picture, best frame rate. Nothing may cost
picture quality or sound; every shim is an ABI translation or a diagnostic, default OFF.

## Layout

    AGENTS.md              operating contract (rules, boundaries, work loop, security)
    README.md              this file
    docs/STATUS.md         single source of truth: phase, current wall, reproduction, next
    docs/ROADMAP.md        phases, gates, progress %
    docs/HISTORY.md        one line per closed wall
    rtc/                   launcher + layer workspace (in-process IAT hooks, frame/crash log)
    rtc/config/            layer.toml (real target) and layer.example.toml (neutral starter)
    proxy/                 proxy-DLL workspace: one source tree, seven modules
    proxy/exports/*.txt    data-only export lists and return policy (grammar in rtc-proxy build.rs)
    proxy/modules.toml     module -> proxy DLL name map
    tools/verify.ps1       the gate: build + test + check, stops at first failure
    tools/scratch/         standalone diagnostic probes (not part of any crate)

## Toolchain
rustc/cargo 1.98.0, target `x86_64-pc-windows-msvc`, `[net] offline = true`, static CRT
(`rtc/rust-toolchain.toml`, `proxy/rust-toolchain.toml`, `.cargo/config.toml` in each workspace).

## Build and test (definition of done)

    powershell -NoProfile -File tools/verify.ps1

Runs `rtc` build+test, the seven `proxy` module tests, the proxy DLL build, and `check --exe <image>`.
Every new control is an env flag, default OFF; the table lives in the source and in `docs/STATUS.md`.

## Status
REPORTED from `docs/STATUS.md`: phase E1k (the image must live past its first tick). The image boots
through streaming setup and records command lists, then faults in its audio worker path; no frame yet.
Build/test/check are green locally (MEASURED). See `docs/STATUS.md` for the current wall and next step.

## License
MIT.