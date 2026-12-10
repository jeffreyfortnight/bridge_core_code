# E3 — `RTC_DEV_CMDSIG_SKIP` x3 repeat: command-signature creates (2026-12-10)

The J9h6 verdict on this family was confounded by an early init throw. Since then PROD gained
`RTC_ALLOC_SKIP_ASSERT`, so the repeat asked whether a clean run is now possible.

## Runs (MEASURED, `bounded_run.ps1 -NoCmdSig`, one at a time, preflight ~33 GiB free)

| tag | wall | firsttick | duration | exit |
|---|---|---|---|---|
| `e3-nocmdsig1` | `IMG+0x19f4f58` | 0 | 12.99 s | `0x80000003` |
| `e3-nocmdsig2` | `IMG+0x19f4f58` | 0 | 12.57 s | `0x80000003` |
| `e3-nocmdsig3` | `IMG+0x19f4f58` | 0 | 12.69 s | `0x80000003` |

3/3 identical: the title dies **before firsttick** at `IMG+0x19f4f58` — the known pool-commit
endpoint (`RTC_POOL_COMMIT=demand`, "not viable yet"). Failing the command-signature create removes
an object the title needs during init, so the run never reaches the marker phase.

## Verdict: STILL CONFOUNDED — not a verdict on the latch

`RTC_ALLOC_SKIP_ASSERT` did not change this: the confound is the missing command signature itself,
not the allocator assert. No clean ON run is possible with an all-or-nothing skip, so the family
cannot be tested this way.

The flag is deleted in this commit (AGENTS §6a) as an unusable instrument: an instrument that cannot
produce a firsttick run can never produce a wall verdict. A future test of this family needs a
*translation* fix (header-correct command-signature desc — the contract is already measured: 5 creates
per run, `RTC_DEV_CMDSIG_XLAT=1` in PROD), compared against a real symptom, not a skip.
