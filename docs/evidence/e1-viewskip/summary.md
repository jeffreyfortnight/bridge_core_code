# E1 — view-create family: `RTC_DEV_VIEW_SKIP` x3 (2026-12-10)

Hypothesis H1: forwarding RTV/DSV creates (device slots 20/21) is a remover of the J8 class — a
console descriptor the PC driver accepts synchronously and latches ~0.6 s later. It was the only view
family never cleanly A/B'd. (`docs/evidence/e1/` is the older deferred-release static analysis, not
this series.)

## Runs (MEASURED, `bounded_run.ps1 -ViewSkip`, one at a time, preflight 36 GiB free)

| tag | wall | firsttick | survival_ms | fatal | 2474606 |
|---|---|---|---|---|---|
| `e1-viewskip1` | `IMG+0x247af2d` | 1 | 2734 | 2 | 0 |
| `e1-viewskip2` | `IMG+0x247af2d` | 1 | 2578 | 2 | 0 |
| `e1-viewskip3` | `IMG+0x247af2d` | 1 | 2688 | 2 | 0 |

The terminal event in all three is **not** an assert: `UEF reached code=0xc0000005 at=
nvwgf2umx.dll+0xad550c` — an access violation inside the NVIDIA UMD, 2.6-2.7 s after firsttick. The
production endpoint (`IMG+0x2474606`) is never reached (`2474606=0`), and the loading burst that
precedes it never happens.

## Verdict: the all-or-nothing skip is an invalid discriminator (REFUTED as an instrument)

The title creates RTV/DSV descriptors, we answer `S_OK` without creating anything, and the driver
later dereferences a descriptor that does not exist. That is a *new* fault created by the treatment,
not a measurement of the latch: the patient dies of the medicine. `2474606=0` here is not evidence
that the view family is the remover — the title never reaches the phase where the latch happens.

## Offline header audit of the forwarding call (free, no launch)

`gdkx/headers/Microsoft GDK/261000/xbox/include/gen9/d3d12_xs.h`:

    CreateRenderTargetView(pDevice, pResource, pDesc, DestDescriptor)
    CreateDepthStencilView (pDevice, pResource, pDesc, DestDescriptor)
    CreateUnorderedAccessView(pDevice, pResource, pCounterResource, pDesc, DestDescriptor)

Console RTV/DSV have the **same arity and order as the PC API** — unlike UAV, where the console puts
`pCounterResource` before `pDesc` (that difference was the J8 wall). So the J8-class argument defect
does **not** exist for slots 20/21; the remaining risk in this family is desc *content*, which the
`VIEWANOM`/`SRVANOM` checks already cover and which were refuted in J9h (dim/mip/format compatibility
with header-correct offsets, no anomalies).

## Decision

- No bisection (RTV-only vs DSV-only): the mechanism is understood — a missing descriptor of the pair
  faults the UMD, so a bisect would re-measure the AV, not the latch. Machine time goes to E2/E4.
- `RTC_DEV_VIEW_SKIP` and the two skip handlers are **deleted in this commit** (AGENTS §6a): the
  instrument cannot produce a verdict. The knowledge stays here.
- The view family is left with **no measurable defect**: same call shape as PC (header), descs
  checked (VIEWANOM, refuted), forwarding refuted as the latch trigger by the J8-class reasoning plus
  this audit. If the wall later shows a view-specific symptom, reopen with a *translation*
  instrument, never with a skip.
