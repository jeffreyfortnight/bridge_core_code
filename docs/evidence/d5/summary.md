# D5 — docs/gate sync and E1k status (MEASURED, 2026-12-08)

Gate: `docs/evidence/d4b/verify.log` — `verify.ps1` ALL PASS on the final code state (the refuted
D4b gate is removed; D4a remains the production default). `tools/flag_lint.py` OK.

## Checklist against the brief

- D0 (hardware/thermal guard, 30 s cooldown, 3-run cap + 120 s pause, load preflight): committed
  `638858e`, one `d0-safety` run with `load_before` recorded.
- D1 (probe slot 48 + sanity, D1 matrix refuting the old slot-87 verdict): committed `7cf64fc`.
- D2 (static W-fatal name, call chain, queue slot 0x23, V-C): committed `de6f5b9`.
- D3 (per-thread ring extended to queue/views; wall-thread dump): committed `a922300`.
- D4a (committed fallback for a failed heap open, textures only): 5/5 ON `0x5707b8c=0`, OFF 3/5
  reproduces; promoted in the same commit as STATUS/HISTORY/ROADMAP (`af94283`).
- D4b (conditional on V-A): V-A REFUTED in one diagnostic and 3 clean ON runs; the gate and code
  were deleted, not left default-OFF. `docs/evidence/d4b/summary.md`.
- No fake `S_OK` / skip-assert / quality reduction was added. VA mismatch for D4a and the
  64 KiB reserve-window debt are explicit in STATUS Risks.
- All closed-wall guards are 0 in the final production stack runs; the new endpoint
  `IMG+0x2474606` is counted separately.
- E1k is NOT tagged: the second wall never closed. The new/remaining wall is named above with its
  static cause class and refuted hypotheses.

## Docs == code == runner

`RTC_SLOT85_HEAP_FALLBACK=1` in the runner and STATUS Reproduction; `docs/FLAGS.md` lists it in the
production stack with `-NoHeapFallback` as the A/B control. No `RTC_QUEUE_SLOT23_IMPL` flag exists
in code, runner, or registry. SKILL.md §5 carries the D1 heap-open contract, the D2 fatal/queue
name, the D3 ring method, and the D4b anti-pattern.

## Next measurement (not a fix)

Name the failing release/container verification behind `IMG+0x2474606` on the wall thread. D2
shows a deferred-release drain (`IMG+0x2474740`) and an STL-style check (`IMG+0x4fb0ad0`); D4b
showed that queue submission is not the trigger. No new gate until that verdict exists.
