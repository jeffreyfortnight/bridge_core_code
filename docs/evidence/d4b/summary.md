# D4b — console queue slot `0x23` hypothesis (MEASURED: REFUTED)

D2 named slot `0x23` as `ExecuteCommandLists2X` from the vendored GDKX header and left the W-fatal
trigger at **V-C**, with V-A (the unimplemented slot causes the abort) as the leading hypothesis.
D3's wall-thread ring at `IMG+0x5707b8c` contained queue slots `0x12/0x13`, but not `0x23`.

A gated experiment translated slot `0x23` to the PC `ExecuteCommandLists` submit (token and
`NO_SWITCH_BUFFER`/`CHAIN_SEGMENTS` flags logged but not emulated, following the larp PRECEDENT).
It was never promoted and has now been **removed** from the code; the production path keeps the
honest `E_NOTIMPL` for console-only slots. No 5/5 campaign was started after the regression below.

## Measurements

| run | gate | `2474606` | `1d52fa1` | placed | `survival_ms` | note |
|---|---|---:|---:|---:|---:|---|
| d4b-diag1 (pid 2696) | ON + `-DiagPsoThread` | 12 | 7 | 3 | 3484 | DIAG-hot, perturbed; ring at fatal has NO `0x23` |
| d4b-on1 (pid 8292) | ON | 8 | 11 | 3 | 953 | clean stack |
| d4b-on2 (pid 4836) | ON | 12 | 7 | 3 | 3125 | clean stack |
| d4b-on3 (pid 24840) | ON | 12 | 7 | 3 | 3407 | clean stack |
| D4a ON baseline (5 runs) | OFF | 10-12 | **0** | **226** | 21922-22546 | `docs/evidence/d4a/` |

The single translated call was logged as:

```
OBJ QUEUE slot=0x23 ExecuteCommandLists2X count=1 token=0x1 flags=0x0 -> PC ExecuteCommandLists
```

Per-thread ring at the W-fatal (diag1, wall tid 4660): `[0x12, 0x6c, 0x85, 0x12, 0x6c, 0x85,
0x12, 0x12]` — no `0x23` on the thread that trapped. The queue translation executed, but the
abort still fired.

## Verdict

**V-A REFUTED**: translating `ExecuteCommandLists2X` does not remove `IMG+0x2474606` (0/4 runs),
and in 3/3 clean runs it revives the previously closed audio-latch guard `IMG+0x1d52fa1` (7-11
hits, only 3 placed resources versus 226 in the baseline). A plain PC submit without the console
frame-pipeline token is not a valid contract; treating it as a fix would be a guessed fix and a
quality/robustness regression. The gate is deleted, not left "just in case".

The W-fatal stays **V-C / open**. D2's static finding still stands: the trap is an abort reporter
reached through a deferred-release drain and a container verification failure. A `_com_error` throw
from `d3d12.dll`/`D3D12Core.dll` precedes it in these logs, but the same throw class occurs in
baseline runs too, so it is not named as the cause. Next measurement must establish which
deferred release/verification fails; no new gate without that verdict.
