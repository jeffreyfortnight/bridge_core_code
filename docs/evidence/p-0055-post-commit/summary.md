# P-0055 — post-commit bounded regression, E1k probe, docs

Stability protocol kept: one launch per invocation, 60 s hard timeout, `taskkill /T /F`,
free-commit preflight, 10 s cooldown, flag mode logged in `launcher.out.txt`, no DR.

## MEASURED post-commit runs

| tag | mode | pid | wall | `0x344196` | `0x56b69` | duration (s) | free before -> after (GiB) |
|---|---|---:|---|---:|---:|---:|---|
| `p-0055-post-commit` | `xg-full+mixed+alloc-exact` | 2652 | `IMG+0x56b69` | 0 | 10 | 24.11 | 38.37 -> 38.24 |
| `p-0055-baseline` | `baseline` | 5936 | `IMG+0x51fbd71` | 0 | 0 | 20.74 | 38.19 -> 38.09 |

No timeout, no stale process, no working-set growth alarm, no recurrence of `0xf2cc4b`
or a sentinel execute. The baseline still ends at the old wall; the fix stack still ends at
`IMG+0x56b69`. Across the P-0054/P-0055 bounded runs free commit drifted 39.2 -> 38.1 GiB;
still far above the 12 GiB refusal threshold, so the heap-cache debt is recorded but not
acted on.

## E1k probe — NOT achieved, gate stays OPEN

`E1K firsttick` occurs once in both runs (fix-stack pid 2652 at typed-log line 15093), but
the process terminates at `IMG+0x56b69` (line 156489) with an unhandled AV on one thread.
The runner measured whole-process duration 24.11 s / 20.74 s, but that is **not** the gate:
E1k requires ≥ 2 s past `firsttick` on **all** threads. The title never reached that state;
no all-thread survival was measured. E1k is NOT closed and no phase tag is added.

## Docs and gate

`verify.ps1` -> ALL PASS after the final source state. STATUS records the bounded protocol,
the two flag states (`RTC_ALLOC_INFO_FORMAT_EXACT`, `RTC_XMEM_SCATTER_MIXED`), the open
`0x56b69` producer, the slots 8/9 contract defect, and E1k OPEN.
