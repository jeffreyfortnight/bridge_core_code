# E2 — `RTC_DIAG_SIG_NOFWD` x3: the Signal forward as a latch trigger (2026-12-10)

Hypothesis H2: forwarding `Signal` on the title's shared fences is the deferred trigger of the
`0x887A0001` latch (the SIG burst ends ~2.9 s before every flip; SIG-clamp changed only values, never
the call).

## Runs (MEASURED, `bounded_run.ps1 -DiagSigNoFwd`, one at a time, preflight ~36 GiB free)

| tag | wall | firsttick | survival_ms | fatal | 2474606 | DEVLOST lines |
|---|---|---|---|---|---|---|
| `e2-signofwd1` | `IMG+0x2215c35` | 1 | 30796 | 2 | 0 | 0 |
| `e2-signofwd2` | `IMG+0x2215c35` | 1 | 30828 | 2 | 0 | 0 |
| `e2-signofwd3` | `IMG+0x2215c35` | 1 | 30921 | 2 | 0 | 0 |

3/3 identical: **no device loss at all** (`DEVREMOVED`/`DEVLOST` = 0 lines), and the run ends at
`IMG+0x2215c35` with `code=0xc0000005` — that is the title's own watchdog trap (`mov dword [0],0`),
fired after ~30.8 s of no progress.

## Verdict: REFUTED as a discriminator (the treatment stops the workload)

Suppressing the forward makes the title's frame-fence wait unsatisfiable: the title stops submitting
work, so no device call is ever made after the stall and the latch has nothing to latch. The absence
of `0x2474606` here is **not** evidence that Signal forwarding causes it — it is evidence that the
latch requires the title to keep using the device.

Two facts do come out of this series (recorded, both MEASURED):

1. `IMG+0x2215c35` is the title's **no-progress watchdog**, not a device fault: it is the endpoint
   whenever the title's wait cannot complete, and it is reached by a deliberate write to address 0.
   The same endpoint appears in production runs (`j9h-hrdrB`, `j9h-hrdr2C`) — so at least some of the
   watchdog stalls are an unsatisfiable wait, consistent with H-WD but still not naming the fence.
2. The `0x887A0001` latch is downstream of continued device use: kill the workload and it disappears
   together with the workload.

## Decision

`RTC_DIAG_SIG_NOFWD` is deleted in this commit (AGENTS §6a): as an instrument it cannot separate
"Signal forward is the trigger" from "the title stopped". A future test of the same hypothesis needs
a *translation* change (e.g. forward the signal on a PC queue the title actually uses, or mirror the
value into the fence object the driver reads), not a skip.
