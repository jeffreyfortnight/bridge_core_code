# B3 — contract translations for the two "failed create" endpoints

Verdict source: B1 (`V-B`: resource contracts, PSO slot 86 REFUTED) and B2 (per-thread ring named
slot `0x6c` on the wall thread). Both gates are DIAG/A-B, default OFF; the old path remains
reproducible. No assert skip was added, no fake `S_OK`: the PC creates the resource or we return its
honest HRESULT.

## What was implemented

| Flag | Contract | On |
|---|---|---|
| `RTC_SLOT85_RESERVED_OK` | slot 133 accepts a `MEM_RESERVE` VA; the console reserves the pool before mapping pages | RESERVED_OK |
| `RTC_ALLOC2_NO_POISON` | slot 108 never forwards `SizeInBytes = u64::MAX` / high dword != 0; falls back to the layer's own allocation model | ALLOC2_NO_POISON |
| `RTC_SLOT85_RESERVE_COMMIT` | a 64 KiB `MEM_COMMIT/PAGE_READWRITE` window at the placement VA before the PC heap open (B4, added after the heap-open measurement) | RESERVE_COMMIT |

`verify.ps1` is ALL PASS after every step: `verify.log`, `verify-2.log`, `verify-3.log`,
`verify-4.log`, `verify-5.log`, `verify-6.log`, `verify-final.log` in this directory and in
`docs/evidence/b4/`. New pure unit tests cover `region_state_ok`, `alloc2_poisoned`,
`commit_window`; all ran in the gate.

## A/B (one bounded run at a time, preflight + cooldown)

| Run | Flags | Endpoint | `5707b8c` / `abfe1b` / `34c0bd` | e1k |
|---|---|---|---|---|
| `b3-off-control` (pid 28924) | none (control) | `IMG+0xabfe1b` | 0 / 12 / 0 | OPEN-fatal, killed after fatal |
| `b3-on1` (pid 31556) | RESERVED_OK + ALLOC2_NO_POISON | `IMG+0x14a6390` | 0 / 0 / 0 | OPEN-fatal |
| `b4-on2` (pid 30288) | + RESERVE_COMMIT | `IMG+0x14a6390` | 0 / 0 / 0 | OPEN-fatal |
| `b4-ring2` (pid 9948) | all three + DIAG ring | `IMG+0x14a6390` | 0 / 0 / 0 | OPEN-fatal |
| `b4-noswizzle` (pid 11648) | all three, `-NoSwizzle` | `IMG+0x14a6390` | 0 / 0 / 0 | OPEN-fatal |
| `b4-on4` (pid 26576) | all three + NO_UAV (later reverted) | `IMG+0x14a6390` | 0 / 0 / 0 | OPEN-fatal |

**MEASURED:** with the gates ON both old endpoints are gone in every clean run (5/5); the control
with gates OFF reproduces `IMG+0xabfe1b`. This is progress, **not** an E1k close: the title now
fails later at `IMG+0x14a6390` (B4) and `survival_ms` is still ~13-14 s. The gates are NOT promoted
to the production stack; 5/5 promotion requires no fatal after firsttick and `survival_ms >= 2000`.

The pipeline-container fix sketched in the brief (slot 86) was deliberately NOT implemented: B1
MEASURED no PSO slot in the create chain and B2 found no slot 0x56 in the wall thread's ring.

## Refutations recorded in B4

- `-NoSwizzle`: same endpoint, so swizzle layout is not the cause of the new wall.
- Dropping `ALLOW_DEPTH_STENCIL` from the 3D texture: `IMG+0x14a6639`, `0xC0000005`, placed=1,
  no firsttick — a regression; the gate and code were deleted.
- Dropping `ALLOW_UNORDERED_ACCESS` instead: same `IMG+0x14a6390` — no effect; deleted.
- `-DebugLayer`: enabled validation but moved the fatal to `IMG+0x247af2d` at 18 s with placed=3;
  it perturbs the run and yields no verdict for this wall.
