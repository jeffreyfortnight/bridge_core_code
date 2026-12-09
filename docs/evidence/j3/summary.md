# J3a — device-loss causality: evidence before code (MEASURED)

Scope: Rust oracle, production stack from `docs/STATUS.md`, no debug layer. Every claim below is
from files already in the repository; no new launch was performed for this section.

## Correction to the task premise

`QWEN_OUTPUT33.md` §1.1 assumes `docs/evidence/j2-reswrap-on*/typed.log` contains
`DEVREMOVED … recent_gpu:[…]` and asks for the last EXEC entry in each of the five ON runs.
**MEASURED, refuted:** none of the five `j2-reswrap-on{1..5}/typed.log` files contains
`recent_gpu`, `DEVLOST` or any `EXEC` entry (`grep -c recent_gpu` = 0 in each). Those runs used
the reproduction stack without `-DiagDevWatch`; the GPU ring is gated by
`RTC_DIAG_DEV_WATCH` (`devwrap.rs:313-318`). The J2 logs contain only `DEVREMOVED at=IMG+0x2474606
reason=0x887a0001 t_ms=…` (`docs/evidence/j2/summary.md`). Therefore no last EXEC can be
extracted from J2 evidence; inventing one would violate AGENTS.md §2/§5.

## Existing watch captures (MEASURED)

Debug layer OFF in all of these; wall `IMG+0x2474606` and reason `0x887a0001` throughout.

| evidence | firsttick → DEVREMOVED | GPU ring at DEVLOST | EXEC entries |
|---|---|---|---|
| `h2/devwatch_excerpt.txt` run2 | 15323046 → 15349250 | 12 SUBST, SIG, FALLBACK, SIG | 0 |
| `h2/devwatch_excerpt.txt` run4 | 15777031 → 15800906 | SUBST, SIG, FALLBACK, SIG | 0 |
| `i2/noswizzle-devlost.txt` | 17050203 → 17073421 | SUBST, SIG, FALLBACK, SIG | 0 |
| `j1/pcring-run5.txt` | 18939125 → 18961812 | PC-call ring + create ring | 0 GPU EXEC |

`h2/summary.md` already records the same verdict for runs 2 and 4: no `EXEC` event in the GPU
ring, so no submit through our wrapper can be named there. The last typed line before the wall
in J1 run 5 is `OBJ QUEUE slot=0x23 off=0x118 past measured PC vtable -> E_NOTIMPL` (console
`ExecuteCommandLists2X`). All five J2 ON logs contain that `0x23` line, and contain no
`OBJ QUEUE slot=0xa` line.

## Static path (MEASURED by reading code)

- `objwrap.rs:785` `queue_execute_command_lists` forwards a **PC queue slot 0x0a** call and calls
  `gpu_ring::note_exec` after `exec()` (`objwrap.rs:811-818`).
- `objwrap.rs:1225` installs that wrapper only for `Kind::Queue`, slot `0x0a`. Console queue
  slot `0x23` falls through to `past_measured` (`objwrap.rs:329-342`), returns `E_NOTIMPL` and is
  **not** converted into a PC submit. That matches the refuted D4b gate in `docs/STATUS.md`.
- The shared `gpu_ring` is N=16 with SIG/WAIT/SUBST coalescing (`devwrap.rs:296-359`). The
  section-1.2 dedicated EXEC ring is still worth adding: it distinguishes "no submit ever"
  from "submit existed but was evicted" with a monotonic sequence number, at the same DIAG-cold
  gate and without changing the forwarded call.

## Falsifiable hypothesis for the code measurement

If `exec_ring` at `DEVLOST` is empty over 5 ON runs with `-DiagDevWatch -DiagResWrap`, the
device loss is **not attributable to a specific forwarded PC submit**; the wall must be treated
as an async/D3D12Core-side fault or a console-side command path that never enters our queue
wrapper. If it is non-empty and a stable `(seq,count,first_list)` precedes all five losses,
that submit is the candidate for §1.3 synchronous reason confirmation. Until then the direct
`Map` failure remains a named correctness defect, not a proven cause of `0x887A0001`.

## Runtime measurement (MEASURED)

Code: dedicated N=64 monotonic `exec_ring` at `devwrap.rs`, noted in
`queue_execute_command_lists` (`objwrap.rs`) and dumped only in the cold `DEVLOST` line.
Gate: `RTC_DIAG_DEV_WATCH=1` (already DIAG-cold, default OFF). `tools/verify.ps1` ALL PASS:
`verify-exec-ring.log` (116 proxy tests per module, including the new wrap-order test; C++
ctest and flag lint green). No new flag was added.

Five strictly serial bounded runs: `tools/scratch/bounded_run.ps1 -Tag j3-exec{1..5}
-DiagDevWatch -DiagResWrap`; one launch at a time, preflight free commit 24.29-25.05 GiB,
60 s hard timeout, 10 s cooldown. Raw typed logs copied to `../j3-exec{1..5}/typed.log`.

| run | firsttick t_ms | DEVREMOVED t_ms | DEVLOST t_ms | exec_ring | Map failures | wall | survival_ms |
|---|---|---|---|---|---|---|---|
| j3-exec1 | 49243328 | 49270718 | 49271296 | `(empty)` | 2 | `IMG+0x2474606` | 27968 |
| j3-exec2 | 49330671 | 49352453 | 49352453 | `(empty)` | 2 | `IMG+0x2474606` | 21985 |
| j3-exec3 | 49399718 | 49421984 | 49422531 | `(empty)` | 2 | `IMG+0x2474606` | 22813 |
| j3-exec4 | 49450937 | 49473125 | 49473671 | `(empty)` | 2 | `IMG+0x2474606` | 22734 |
| j3-exec5 | 49501812 | 49524062 | 49524078 | `(empty)` | 2 | `IMG+0x2474606` | 22453 |

Every `DEVLOST` line has reason `0x887a0001` and `execs:[(empty)]`; no run has an
`execs:[total=…]` dump. Guards in every summary: `1d52fa1=0 555e3b1=0 f2cc4b=0 6eb888=0
51fbd71=0 344196=0 56b69=0 5707b8c=0 abfe1b=0 34c0bd=0 14a6390=0`, `sentinel=0`,
`pagenum_unaligned=0`, `skipassert=2`; `2474606` count 12-13, `e1k=OPEN-fatal`. The two
`RESWRAP INVALID … slot=0x8 (Map) hr=0x80070057` lines still appear 5/5, with the same
caller as J2. Debug layer OFF; endpoint and guards match the J2 A/B, so the new ring did not
perturb the wall.

## Verdict

- **MEASURED (DoD met, negative branch):** no forwarded PC `ExecuteCommandLists` exists
  before any of the five device removals. There is no `(seq,count,first_list)` to name and no
  stable submit to test synchronously. Section 1.3 (`RTC_DIAG_SUBMIT_WATCH`) is therefore
  **not implemented**: a per-submit GPU sync would add a known perturbation while observing
  zero events, and the task itself requires rollback if the endpoint moves.
- **MEASURED:** the loss is not attributable to a submit passing through our PC queue wrapper.
  This is narrower than "no GPU submit happened": console queue slot `0x23` is still
  `E_NOTIMPL` and is the last typed line before the wall in J1; work submitted by
  D3D12Core-side/console path outside our wrapper remains unobserved.
- **HYPOTHESIS:** async GPU fault from a path outside the wrapped PC queue, with the console
  `0x23` `ExecuteCommandLists2X` path as the leading candidate. What would settle it: a
  read-only, endpoint-preserving trace of that console path's command-list arguments (or a
  carefully gated GBV capture), then repeat 5/5 with guards unchanged.
- **UNKNOWN:** whether the direct `Map` E_INVALIDARG contributes to the eventual removal. Its
  ~20 s gap and different HRESULT still forbid a causal claim; J3b tests the correctness fix
  separately. No H3/G3 gate is promoted and E1k stays open.
