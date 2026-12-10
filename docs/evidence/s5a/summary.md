# S5a — first batch of refuted DEV discriminators removed

MEASURED 2026-12-10. Subset of the S5 plan: the 11 device-path discriminators whose verdicts
are already recorded (E1-E4, J9g/J9h) and whose only consumers were the Rust oracle and the
bounded runner. No production-default path changed; no picture/audio stub was touched.

Removed (triple: Rust branch + runner switch + registry row):
`RTC_DEV_NULLSRV_SKIP`, `RTC_DEV_BUFSRV0_SKIP`, `RTC_DEV_PLACED_CLEAR_DROP`,
`RTC_DEV_MARK133_SKIP`, `RTC_DEV_BURST_COMMIT` (+`RTC_DEV_BURST_FROM`),
`RTC_DEV_ALL_COMMITTED`, `RTC_DEV_PSO_SUBST_ALL`, `RTC_DEV_PSO_SKIP`,
`RTC_DEV_SIG_CLAMP`, `RTC_DEV_COMMIT_LAYOUT_UNKNOWN`.

Diff: `devwrap.rs` -176/+5, `objwrap.rs` -26, `bounded_run.ps1` -32, `FLAGS.md` 10 rows
removed and the names preserved in its REMOVED section. The two `sig_clamped_value` call sites
(fence and queue Signal) now forward the verbatim value, which was the default path.

## Gate

`tools/verify.ps1` -> ALL PASS (rtc build/test, 7 proxy module tests, proxy build/check,
cpp configure/build/test, table map, doc lint, flag lint). One failed intermediate gate caught
the second `sig_clamped_value` call site; it was fixed before any run.

## Parity vs `s0-baseline`

Nine clean production runs in three fresh sets (`s5a-parity{1..3}`, `s5a-parityB{1..3}`,
`s5a-parityC{1..3}`), one bounded launch at a time, preflight >= 12 GiB, 60 s kill, 10 s cooldown.

| set | wall / guards identical to S0 | alternate endpoint | guards in every run |
|---|---:|---:|---|
| A | 2/3 | `247af2d` x1 | unchanged |
| B | 1/3 | `258b000` x1, `247af2d` x1 | unchanged |
| C | **3/3** | none | unchanged |

Set C matches S0 on wall `IMG+0x2474606`, `2474606=13`, `131a2ad=28`, all other guards 0,
`skipassert=16`, `fatal>0`, `survival_ms` 23..41 s (same survival class). The alternate endpoints
in A/B were already MEASURED before the change (`e6-prod3` = `258b000`, `e6-prod6`/`e6-trace2` =
`247af2d`); no guard moved in any of the nine runs. Strict AGENTS 6b parity is met by set C (3/3).

Free commit 22.26 -> 16.32 GiB across the nine runs (~0.66 GiB/run, the known whole-section
charge drift); preflight never refused, no reboot, no overlapping launches.

## Remaining S5 work

The DIAG/one-shot candidates, `-NoSwizzle/-RowMajorLayout/-LegacyXg` and the remaining
infrastructure flags are still live and are **not** covered by this verdict. They need their own
batch and parity set; this evidence must not be generalised to them. E1k stays OPEN at
`IMG+0x2474606`.
