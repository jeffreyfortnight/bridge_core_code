# Audit of the E6 closure and the S5a alternate endpoints

MEASURED 2026-12-10, before the D1 doc commit. Method: Python scan of every tracked
`docs/evidence/**/summary.txt` (UTF-8 BOM stripped), extracting `f2cc4b`, `wall`, `placed`,
`committed`, `survival_ms` and the `2474606` guard; plus `mode.txt` inspection of the alternate
endpoint runs. No title launch in this audit.

## E6 — historical `f2cc4b>0` hits

- 64 summaries contain `f2cc4b>0`. Every one has `wall=IMG+0xf2cc4b`, `2474606=0`,
  `survival_ms` 1719..7891, and `placed` either `-1` (trace off, unknown) or `9`/`44` (trace on).
- Representative dirs: `j9-e1kf4`, `j9-e1ks1..5`, `j9-scatter1..8`, `j9-verdict1..3`,
  `j9f-dump1/2`, `j9g-dr2`, `j9g-drarg1/2`, `j9h-rowmaj1..10`, `j9h-m2ct1/2`, `j9h-scat*`.
- No hit has `2474606>0` and no hit reaches the post-J9g population (`placed=226`, wall at
  `IMG+0x2474606` after ~22 s). The 0/10 production + 0/3 DIAG current-stack result in
  `docs/evidence/e6/summary.md` is therefore **not** a lucky 1.7% run: the wall belongs to the
  older early-init stack. HYPOTHESIS (p~1/3) would only apply if the stack were unchanged; it is not.
- Verdict retained: wall closed by demonstrated stack change, **cause of disappearance UNKNOWN**.
  Guard `f2cc4b` stays in the per-run regression list; the wall stays on the STATUS watch-list.

## S5a alternate endpoints — pre-change artifacts

- `IMG+0x258b000`: `docs/evidence/e6-prod3/summary.txt` and `typed-extract.txt` (committed in
  `8d4479c`, i.e. before the S5a code change). `mode.txt`: clean production
  `xg-full+mixed+alloc-exact+cmdlist-console`; no A/B or DIAG bit. It also reappears in
  `s5a-parityB1`. Not a new S5a regression; it is a previously unlisted intermittent endpoint.
- `IMG+0x247af2d`: `docs/evidence/e6-prod6/summary.txt` (pre-S5a, clean production mode) and
  `docs/evidence/e6-trace2` (labelled `diag-trace`). It also appears in `s5a-parity1` and
  `s5a-parityB2` (clean production, post-change). Historically a span/debug-layer endpoint;
  in a clean production run with `skipassert=2` it is a **new lead**, not proof of a debug layer.
- All nine S5a parity runs keep every guard at the S0 values; no guard moved.

## Rule change

`AGENTS.md` §5.10 now records: an unexplained disappearance is monitoring, not a fix; E6 is the
documented exception because the stack change is measured, while the cause remains UNKNOWN.
