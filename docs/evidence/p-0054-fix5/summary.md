# P-0054 — bounded confirmation + gated alloc-info fix

## Stability protocol actually used (MEASURED)

`tools/scratch/bounded_run.ps1`: one launch per invocation, free-commit preflight
(min 12 GiB), hard 60 s timeout with `taskkill /T /F`, 10 s cooldown, flag mode written to
the launcher log, no DR arming, no all-slot/all-thread DIAG. `verify.ps1` (ALL PASS) was run
before the series so the DLLs were fresh. Free commit stayed 39.2 -> 38.7 GiB over five runs.

The first attempt failed before launch: Windows PowerShell's `Start-Process` inherited both
`http_proxy` and `HTTP_PROXY`; the runner now clears those variables in-process. No game
process was left behind.

## One confirming bounded run — `p-0054-confirm`

Mode `xg-full+mixed+slot25-trace`, pid 23860, wall `IMG+0x344196` (7 events) and
`IMG+0x56b69` (10 events). `slot25.log` ended with:

```
slot25 count=1 desc0=ResourceDesc { ..., width: 2560, height: 1440, ..., format: 118, ... }
    -> size=0xffffffffffffffff align=0x0
```

This is MEASURED: our `alloc_info::FAILED.size = u64::MAX` reached the title, and
`IMG+0x344196` asserts its high dword is zero (P-0053 static). `xg_xs.h` names format 118
`XG_FORMAT_D16_UNORM_S8_UINT` (4 bytes); the base `texel_block` table omitted it.

## Fix (default OFF)

`RTC_ALLOC_INFO_FORMAT_EXACT=1` enables `texel_block_ex` with factual bytes for formats
113/114, 116..120, 189..191 from the trusted local GDKX header; base table and A/B unchanged.
Unit test `gdkx_extended_formats_are_factual_and_opt_in` PASS, `verify.ps1` ALL PASS.
`RTC_XG_COPY_EXACT` was NOT added: slots 8/9 have a confirmed header-vs-code defect from
P-0053, but the trace does not make them causal for either endpoint, and changing a hot
copy path without a verdict would be an invented fix.

## MEASURED — five bounded runs, `xg-full+mixed+alloc-exact`

Command: five sequential calls of `bounded_run.ps1 -Tag p-0054-fix5 -XgFull -XgMixed
-AllocExact -TimeoutSec 60 -MinCommitGiB 12`.

| run | pid | `0x344196` | `0x56b69` | wall | free before -> after (GiB) |
|---:|---:|---:|---:|---|---|
| 1 | 28024 | 0 | 10 | `IMG+0x56b69` | 39.20 -> 39.10 |
| 2 | 9696 | 0 | 10 | `IMG+0x56b69` | 39.05 -> 38.98 |
| 3 | 3716 | 0 | 10 | `IMG+0x56b69` | 38.97 -> 38.82 |
| 4 | 8000 | 0 | 10 | `IMG+0x56b69` | 38.81 -> 38.69 |
| 5 | 9396 | 0 | 10 | `IMG+0x56b69` | 38.68 -> 38.74 |

`0x344196` is CLOSED 7 -> 0 in 5/5 by intervention: MEASURED cause = missing format-118
bytes in `GetResourceAllocationInfo`. `0x56b69` is **NOT closed**: 10 handled AV events
each run, all with `rax=0xffffffffffffffff`, write through list cursor `[r14+0x18]`;
the writer of `-1` remains UNKNOWN after static analysis (352 callers) and this bounded
trace. No skip-assert, no image patch, no fake success.

## Verdict

* `0x344196`: CLOSED (5/5 bounded), gated `RTC_ALLOC_INFO_FORMAT_EXACT=1`.
* `0x56b69`: OPEN, producer UNKNOWN. P-0054 criteria not fully met; do not claim the sprint
  gate closed. E1k remains OPEN.
