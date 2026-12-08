# D4a — committed fallback on a failed heap open (MEASURED, 2026-12-08)

Gate: `docs/evidence/d4a/verify.log` — `verify.ps1` ALL PASS (rtc+proxy tests, DLL build,
`check --exe` 0 missing imports, `flag_lint OK`) after the final source state.

## Contract / cause

D1 measured that PC `OpenExistingHeapFromAddress` (slot **48**, not console 87) opens only a fully
committed `PAGE_READWRITE` allocation region. D3 caught the failing create on the wall thread:
`DEV slot=0x85 (#380)`, a 3D 2048x8192 texture in a fresh 7.3 GiB `MEM_RESERVE` region; the 64 KiB
window does not make the region openable, the title receives 0, and `IMG+0x5707b8c` fires.
`RTC_SLOT85_HEAP_FALLBACK=1` now creates a committed PC resource for **textures** when the heap
open fails, instead of returning `E_INVALIDARG`; buffers keep the honest failure (their contents
live at the console VA). The old path stays reproducible with the runner default OFF.
PRECEDENT: larp `heaps.rs` "committed instead" (GPL, contract only).
Debt: a committed resource has a different GPU VA than the console ResourceLocation; acceptable
for E1k survival, not for a finished frame (STATUS Risks).

## A/B — `5707b8c=0` required in 5/5 ON, OFF reproduces

| run | gate | `5707b8c` | `2474606` | `reserve_windows` | fallback fired |
|---|---|---:|---:|---:|---:|
| d4a-on1 (pid 9324) | ON | 0 | 11 | 1 | yes, `#380 hr=0` |
| d4a-on2 (pid 12392) | ON | 0 | 12 | 0 | no (no fresh reserve) |
| d4a-on3 (pid 22456) | ON | 0 | 10 | 0 | no (no fresh reserve) |
| d4a-on4 (pid 13324) | ON | 0 | 12 | 0 | no (no fresh reserve) |
| d4a-on5 (pid 1652) | ON | 0 | 12 | 0 | no (no fresh reserve) |
| d4a-off1 (pid 25372) | OFF | 0 | 12 | 0 | n/a — W-fatal instead |
| d4a-off2 (pid 25132) | OFF | 12 | 0 | 1 | n/a |
| d4a-off3 (pid 8960) | OFF | 12 | 0 | 1 | n/a |
| d4a-off4 (pid 25304) | OFF | 0 | 12 | 0 | n/a — W-fatal instead |
| d4a-off5 (pid 6004) | OFF | 12 | 0 | 1 | n/a |

Every run: `firsttick=1`, `guards[1d52fa1=0 555e3b1=0 f2cc4b=0 6eb888=0 51fbd71=0 344196=0
56b69=0 abfe1b=0 34c0bd=0 14a6390=0]`, `skipassert=2`, `sentinel=0`, `pagenum_unaligned=0`,
`load_before` 10..31. All ten are `e1k=OPEN-fatal` on `IMG+0x2474606` or `IMG+0x5707b8c`.

Direct proof the new branch works (on1, typed log):

```
DEV slot=0x85 (#380) OpenExistingHeapFromAddress hr=0x80070057 heap=0x0
DEV slot=0x85 (#380) ... RTC_SLOT85_HEAP_FALLBACK -> committed resource (larp heaps precedent)
DEV slot=0x85 (#380) heap-open fallback -> committed flags 0x800002 -> 0x2 ... state=0xc0 hr=0x0 res=0x272ca149340
```

## Verdict

**W-heap `IMG+0x5707b8c` CLOSED**: 5/5 ON runs have 0 occurrences; OFF reproduces the wall in
3/5 (all three with a fresh reserved region). The one ON run that actually met a fresh region took
the committed branch and returned `S_OK`; the other four did not allocate one, so the wall was
absent without exercising the branch — that is stated rather than counted as extra proof.
The remaining endpoint `IMG+0x2474606` is NOT fixed by D4a: all five ON runs end there. It is the
separate W-fatal wall and stays open.

## Evidence hygiene

- `d4a-on2/summary.txt` has a second legacy line (`pid=11948`) from an interrupted previous
  session whose `mode.txt`/launcher logs were overwritten by the later run. Only the line whose pid
  matches `launcher.out.txt` (`12392`) is counted.
- `d4a-on1` was recorded before the final test-only source edit; the D4a runtime code is unchanged
  and `verify.ps1` passed after the edit.
- The previous session's `d4a-on3` and this session's first `d4a-off1` launch overlapped by roughly
  10 s at startup (13:47 local). The runner's stale-process preflight passed for all counted runs;
  the overlap is recorded as a stability caveat, not hidden.
- One bounded launch at a time afterwards; 30 s cooldown and the 3-run/120 s series cap were
  enforced by `bounded_run.ps1` (D0).
