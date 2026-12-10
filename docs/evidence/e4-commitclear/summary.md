# E4 — `RTC_DEV_COMMITTED_CLEAR_DROP` x3: the first committed create with a clear value (2026-12-10)

Hypothesis H4: the J6 retry hides the FIRST committed create that carries a console
OptimizedClearValue and fails `E_INVALIDARG` synchronously. A synchronously rejected create can still
leave a deferred trail in the driver (the J8/J9g pattern), and no ledger we own sees that attempt.
Gate: do not pass the clear on the first attempt at all.

## Runs (MEASURED, `bounded_run.ps1 -CommittedClearDrop`, one at a time, preflight ~35 GiB free)

| tag | wall | survival_ms | fatal | 2474606 | 131a2ad | skipassert |
|---|---|---|---|---|---|---|
| `e4-commitclear1` | `IMG+0x2474606` | 38500 | 7 | 13 | 28 | 16 |
| `e4-commitclear2` | `IMG+0x247af2d` | 1203 | 0 | 0 | 0 | 2 |
| `e4-commitclear3` | `IMG+0x2474606` | 22687 | 7 | 13 | 28 | 16 |

Two of three runs reproduce the production endpoint **with guard counts identical to the S0 baseline**
(`2474606=13`, `131a2ad=28`, `skipassert=16`); the third died at the known init endpoint
`0x247af2d` (the intermittent family, not this discriminator).

## Verdict: REFUTED — the first-attempt clear value is not the remover

Dropping the clear on the first committed create changes nothing measurable at the wall. The gate is
deleted in this commit (AGENTS §6a) together with its runner switch and FLAGS row; the knowledge
stays here.

Note for P1b: J6's retry stays the production behaviour (it converts a hard create failure into a
created resource). What E4 rules out is only the *deferred-trail* theory of that rejected attempt.
