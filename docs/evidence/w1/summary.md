# W1 — DbgHelp stack-walking hang dump: instrument landed, hang not yet captured

MEASURED 2026-12-10. `loader/inject.cpp` now extends the timeout-only hang dump with
`StackWalk64` (module+RVA for up to 24 frames per target thread), and `CMakeLists.txt` links
`dbghelp` into the loader. The walk runs only after the bounded runner's hang timeout: one
suspended thread at a time, no symbol files loaded, no hot-path allocation or logging. Gate
`tools/verify.ps1` ALL PASS after the change.

## Bounded runs (one at a time, preflight >= 12 GiB, 60 s kill, cooldown)

| run | mode | outcome | hang dump |
|---|---|---|---|
| `w1-stack1` | `-DiagWatchdogQuit -CppLauncher` | AV, wall `IMG+0x247af2d`, firsttick=1, survival 1485 ms | none (target exited at 21 s) |
| `w1-stack2` | `-DiagWatchdogQuit -CppLauncher` | AV, wall `IMG+0x247af2d`, firsttick=1, survival 1938 ms | none (target exited at 18 s) |
| `w1-stack3` | `-CppLauncher` | int3 `IMG+0x2474680`, firsttick=1, survival 34969 ms | none (target exited at 53 s) |

No run reached the hang timeout, so the new stack-walk path was **not exercised on a real hang**.
H-WD (main thread waiting on an unsatisfiable frame fence) remains neither confirmed nor refuted;
no wait-type verdict may be written from these runs. The instrument is ready for the next hang.

## New evidence from the same runs

- `w1-stack2/typed-extract.txt`: AV at `NTDLL+0xdbbde`, `last_typed_call=
  D3D12SerializeVersionedRootSignature`, read of `0xffffffffffffffff`, nvspcap64 frames — the
  root-signature lead (see `docs/evidence/rootsig-nofwd/summary.md`).
- `w1-stack3/typed-extract.txt`: int3 at `IMG+0x2474680` after the same root-sig call; the
  chunk-allocator assert endpoint reappears despite `RTC_ALLOC_SKIP_ASSERT=1` (skip count 12).
- `w1-stack1/typed-extract.txt`: span assert at `IMG+0x247af2d` was skipped
  (`RTC_SPAN_SKIP_ASSERT=1`), then the target died with an AV — this is not a debug-layer run.

Free commit stayed >= 13.39 GiB; no reboot, no overlapping launches.
