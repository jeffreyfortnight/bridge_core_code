# B0 — post-fatal hang: instrumentation added, no hang reproduced

## What was added (cold path only)

- Launcher (`rtc-launcher`): on a wait timeout with the target still alive, `dump_hang_threads(pid)`
  walks `TH32CS_SNAPTHREAD`, and for every thread of the target resolves
  `ThreadQuerySetWin32StartAddress` (ntdll `NtQueryInformationThread`, class 9) plus the module and
  the offset inside it, then appends `HANG tid=<id> start=<addr> module=<dll> +<rva>` to
  `%LOCALAPPDATA%/rtc/logs/hang-<pid>.log` and prints `RUN_TIMEOUT hang_threads=<n>`.
- Runner: when the launcher was killed, `hang-<pid>.log` is copied into the run's evidence dir.

Nothing runs unless the 60 s cap expires with the process still alive, so the cost is zero on a
normal run.

## Measurement

| Run | Endpoint | Exit | Timeout |
|---|---|---|---|
| b0-hang1 (pid 13208) | `IMG+0xabfe1b` | 0x80000003 | no |
| b0-hang2 (pid 30364) | `IMG+0x5707b8c` | 0x80000003 | no |

**No hang reproduced in these two runs**, so the dump did not fire and no thread name is claimed.
The earlier frequency (3 of 7 runs before this sprint) makes it intermittent; the next occurrence
will produce the dump automatically and the `module=... +<rva>` field will name the thread
statically with `tools/disasm.py` / `tools/pe_rva.py`.

Verdict: **UNKNOWN, instrumented.** No fix is written for a cause that is not measured.

## B0 follow-up (MEASURED)

`b3-off-control` (pid 28924) hung after the fatal but produced no dump: the runner's 60 s kill beat
the launcher's own 60 s wait. The runner now sets `RTC_RUN_TIMEOUT_S = TimeoutSec - 5`, so the
launcher dumps first. In `b4-on2` (pid 30288) the dump fired: `RUN_TIMEOUT after 55s`, 89 threads,
`hang-30288.log` committed with the run. The fatal thread tid 11640 starts at `IMG+0x2215ea0`
(generic title worker thunk, `hang_tid11640_start.txt`); most of the 89 threads share that start.
Cause of the non-exit remains UNKNOWN; no A/B fix is claimed.
