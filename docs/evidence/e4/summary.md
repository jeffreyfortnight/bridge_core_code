# E4 — keepalive A/B: premature-free hypothesis REFUTED (MEASURED, 2026-12-08)

E2 named the verified object as ours (`owner=d3d12_xs.dll`) and measured `[slot12 result] = -1`.
The leading hypothesis was that `objwrap::w_release` frees the real PC object while the title's
deferred-release drain still holds a reference. The diagnostic `RTC_OBJ_RELEASE_KEEPALIVE` kept
refs decrementing but suppressed the real free for the whole process (leak by design, never a
production fix). A/B on the current promoted stack, D0 limits, strictly serial:

| run | gate | `2474606` | `1d52fa1` | placed | `survival_ms` | `e1k` |
|---|---|---:|---:|---:|---:|---|
| e4-ka-on1 (pid 18780) | ON | 10 | 0 | 226 | 22438 | OPEN-fatal |
| e4-ka-on2 (pid 25028) | ON | 11 | 0 | 226 | 22109 | OPEN-fatal |
| e4-ka-on3 (pid 22780) | ON | 12 | 0 | 226 | 22375 | OPEN-fatal |
| e4-ka-off1 (pid 5128) | OFF | 12 | 0 | 226 | 22797 | OPEN-fatal |
| e4-ka-off2 (pid 24180) | OFF | 12 | 0 | 226 | 22797 | OPEN-fatal |
| e4-ka-off3 (pid 7660) | OFF | 12 | 0 | 226 | 22469 | OPEN-fatal |

Every ON run's typed log confirms `CFG RTC_OBJ_RELEASE_KEEPALIVE=1`; all other closed-wall guards
are 0 in all six; `load_before` 15..26. Gate: `verify.log` — `verify.ps1` ALL PASS.

## Verdict

**V-UAF REFUTED**: never freeing our real objects does not remove `0x2474606` (0/3 ON), and the
endpoint, survival and guards are indistinguishable from 3/3 OFF controls. The `-1` state word is
therefore NOT produced by our immediate `Release` free. No deferred-release/keepalive fix was
written; the diagnostic gate, its runner switch, its flag-registry row, its unit test and the code
branch were **deleted** after the measurement (the final tree is byte-identical to the E2/E3 code
state; `git diff --stat` empty). Nothing leaks by design and no keepalive entered production.

## Next measurement (not a fix)

E1/E2 still stand: the title verifies an object whose vtable and slot-12 function are in our
`d3d12_xs.dll`, and the result's first word is `-1`. Since our release path is refuted as the
source, the next step is to name that slot-12 function and the origin of its `-1` state (our forward
stub vs D3D12Core object reuse vs title-side container mismatch), with a read-only dump of the
slot-12 function's RVA and its real-object state at the abort. No new gate until that verdict.
