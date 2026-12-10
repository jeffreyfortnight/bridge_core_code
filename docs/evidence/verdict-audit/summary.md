# Verdict audit — E1..E4 and injector census

MEASURED 2026-12-10, offline only. Tools: `python tools/verdict_audit.py` (574 evidence dirs
scanned, 512 `summary.txt` files) and `python tools/injector_census.py`. No launches.

## A1 — ON-run classification

Classification rule from the owner: `firsttick=0` => **CONFOUNDED-early**, the family is NOT
refuted; `firsttick>0` + wall `IMG+0x2474606` => CLEAN-REFUTED-candidate; otherwise MOVED-wall.
Mode substrings were fixed from the verdict commits' `mode.txt`: `view-skip`,
`diag-signofwd`, `no-cmdsig`, `committed-clear-drop`.

| family | ON runs | class | facts |
|---|---:|---|---|
| E1 view-skip | 6 (`e1-viewskip1..3`, `j9g-vs1..3`) | MOVED-wall 6/6 | firsttick=1, wall `IMG+0x247af2d`, exit `0xc0000005` (the verdict summary names the NVIDIA UMD AV). Not a clean production-endpoint refutation; the instrument creates its own fault. |
| E2 Signal-no-forward | 6 (`e2-signofwd1..3`, `j9h-signf1/2`, `j9h-wdquit1` combo) | MOVED-wall 6/6 | firsttick=1; 5 land at the title no-progress watchdog `IMG+0x2215c35`, 1 combo at `247af2d`. The workload dies, so this is not a verdict on the flip trigger. |
| E3 command-signature skip | 4 (`e3-nocmdsig1..3`, `j9h-ncsA`) | **CONFOUNDED-early 4/4** | firsttick=0, wall `IMG+0x19f4f58`, exit `0x80000003`. Family **REOPENED**; the skip instrument stays deleted (invalid). Replacement: offline descriptor-acceptance probe, not a no-forward A/B. |
| E4 committed-clear-drop | 3 (`e4-commitclear1..3`) | CLEAN-REFUTED-candidate 2/3, MOVED-wall 1/3 | two at `2474606` with firsttick=1, one at `247af2d`. Verdict stands as measured in `e4-commitclear/summary.md`, but it is 2/3, not 5/5. |

Action: only E3 is reopened by this audit; no flag is resurrected. E1/E2 remain "instrument
refuted, wall moved", E4 remains the 2/3 refutation already recorded.

## A2 — injector census in existing evidence

`nvspcap64`: 3 files / 3 runs — `w1-stack2/typed-extract.txt` (one AV backtrace) and the two
summaries that quote it. `nvspcap`, `RTSSHooks64`, `gameoverlayrenderer64`, `EOSOverlay`,
`DiscordHook`, `GraphicsHook`, `overlayrenderer`, `nvldumdx`: 0 hits in captured evidence.

This does **not** prove the overlay was absent in the other 573 runs: the old evidence keeps only
filtered lines, and module frames appear mostly in VEH backtraces. A cold `INJECTOR` census at
init is required to answer "all runs or part?" — E7 below.

## New rule

A discriminator whose ON runs die before firsttick is CONFOUNDED, not REFUTED: the family stays
open; the instrument is deleted; use an offline descriptor-acceptance probe instead.
