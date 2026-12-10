# E6 — scatter wall `IMG+0xf2cc4b`: CLOSED on the current stack

MEASURED 2026-12-10. Verdict label: **closed by disappearance**, not by a fix applied in E6.
No code changed in this series; no failing current-stack run was captured, so no failing-vs-good
trace diff was possible. The cause of the disappearance is UNKNOWN (the earlier J9c-e / J9g
changes are the only candidates; no controlled A/B isolates them).

## Protocol

One bounded launch at a time, `tools/scratch/bounded_run.ps1`, preflight free commit >= 12 GiB,
60 s hard kill, 10 s cooldown. Three labelled DIAG runs (`-DiagTrace`, DIAG-hot; not production)
and nine clean production runs; the S0 baseline is the tenth clean production run.

| series | runs | `f2cc4b` guard | walls observed |
|---|---:|---:|---|
| S0 baseline (production) | 1 | 0/1 | `2474606` |
| `e6-prod1..9` (production) | 9 | 0/9 | `2474606` x8, `258b000` x1, `247af2d` x1 |
| `e6-trace1..3` (DIAG, labelled) | 3 | 0/3 | `131a2ad`, `247af2d`, `2474606` |

`firsttick=1` in all 13. Production `survival_ms` 2031..43156, `fatal=6..8`, all other guards 0.
DIAG survival 43359..49078, `fatal=1/1/6`. `e1k=OPEN-fatal` in all 13: **E1k is not closed by
this verdict**; the remaining wall is the PC device loss at `IMG+0x2474606`.

Free commit (runner preflight / post-cooldown): 31.35 -> 22.17 GiB across the 12 new runs,
~0.7 GiB/run, consistent with the known whole-section charge drift. Preflight never refused;
no reboot, no overlapping launches.

## Historical contrast (REPORTED here, not a current-stack control)

Trace runs with `f2cc4b > 0` exist in `docs/evidence/j9-scatter*` and `docs/evidence/j9h-m2ct*`,
but they land at `placed=9`, `committed=30` (early init) on older stacks. Current production /
DIAG runs reach `placed` ~3300 (DIAG) with `f2cc4b=0`. Treating those old traces as evidence
about the present stack would be false; they are kept only as the record of the reopened wall.

## Verdict

Intermittent scatter death `IMG+0xf2cc4b` does not reproduce in 10/10 clean production runs
(AGENTS §5: >= 10 for intermittent phenomena), so the wall is closed. No gate, flag, or code was
changed, and no causal fix is claimed. The main E1k wall and the watchdog lead stay open.
