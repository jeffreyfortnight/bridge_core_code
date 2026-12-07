# P-0052 — post-commit regression (fix stack + baseline)

Both series ran after commit `d203ec4`, one run at a time, no DR, image read-only.
Command: `tools/repro_p0050.ps1 -Runs 5 -Tag <tag> [-XgFull -XgMixed]`.

## Fix stack (`full+mixed`), 5/5 — `docs/evidence/p-0052-regression-fix/commit.csv`

| run | pid | endpoint | `51fbd71` | `f2cc4b` | `1d52fa1` | `555e3b1` | `6eb888` | sentinel | placed | committed | scatter `ret=1` | firsttick | PAGENUM unaligned |
|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 21172 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 32 | 1 | 0 |
| 2 | 16892 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 32 | 1 | 0 |
| 3 | 12036 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 31 | 1 | 0 |
| 4 | 7492 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 31 | 1 | 0 |
| 5 | 5504 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 32 | 1 | 0 |

No recurrence of `0xf2cc4b` or an alternate AV. `XG_POISON` 0 in all runs.

## Baseline stack (no fix flags), 5/5 — `docs/evidence/p-0052-regression-base/commit.csv`

| run | pid | endpoint | `51fbd71` events | `f2cc4b` | other guards | sentinel | placed | committed | scatter `ret=1` |
|---:|---:|---|---:|---:|---|---:|---:|---:|---:|
| 1 | 25100 | `IMG+0x51fbd71` | 11 | 0 | 0 | 0 | 9 | 30 | 11 |
| 2 | 10560 | `IMG+0x51fbd71` | 11 | 0 | 0 | 0 | 9 | 30 | 11 |
| 3 | 476 | `IMG+0x51fbd71` | 11 | 0 | 0 | 0 | 9 | 30 | 11 |
| 4 | 1260 | `IMG+0x51fbd71` | 11 | 0 | 0 | 0 | 9 | 30 | 11 |
| 5 | 3312 | `IMG+0x51fbd71` | 11 | 0 | 0 | 0 | 9 | 30 | 11 |

The baseline still reproduces the old terminal wall; nothing was silently changed by
default. `11` here is the number of distinct VEH event keys counted by the runner, not the
earlier `6` distinct *code/key* groups in the P-0049 summary — both describe the same trap.

## Gate

`tools/verify.ps1` -> ALL PASS after the final source state. E1k stays OPEN: no ≥ 2 s
all-thread survival was measured. The next named endpoint is `IMG+0x344196` (int3).
