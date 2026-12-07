# P-0058 — E1k gate probe + docs

No new launch: the probe reads the two bounded production logs already on disk. Labels: MEASURED
(command + artifact named), HYPOTHESIS, UNKNOWN.

## Probe (MEASURED)

`tools/scratch/e1k_probe.py` (new, std-only). The proxy log has no wall-clock field, so the gate is
split into what a log can prove and what it cannot:

- a fatal marker after `E1K firsttick` ⇒ **OPEN**, unconditionally;
- no fatal marker is **not** a PASS: the `≥ 2 s on all threads` half needs timestamps the log does
  not carry (UNKNOWN from this artifact).

    python tools/scratch/e1k_probe.py %TEMP%\rtc-typed-7556.log %TEMP%\rtc-typed-2652.log

- pid 7556: `E1K firsttick` at line 15 097 of 162 000, 18 tids active after it, then 22 fatal lines
  (`VEH code=0xc0000005 at=IMG+0x56b69` x6, `UEF reached` x4, plus the int3 copies) → **E1K OPEN**.
- pid 2652: `E1K firsttick` at line 15 093 of 163 140, same shape → **E1K OPEN**.
- The marker sat at ~9 % of each log and the crash closed the log, so no frame was presented. E1k is
  open on substance, not only for lack of timestamps: the terminal AV at `IMG+0x56b69` is the last
  thing both runs do (P-0056).

## placed / committed spread (MEASURED, timing, not the wall)

| run | `REAL CreatePlacedResource hr=0x0` | PC rejections (`hr=0x80070057`) → committed fallback | E1K firsttick line | `UEF` |
|---|---|---|---|---|
| pid 7556 | 136 | 97 | 15 097 / 162 000 | 4 |
| pid 2652 | 113 | 83 | 15 093 / 163 140 | 4 |

Both modes are the existing fallback contract (P-0032: non-transferable textures go to a committed
pool). The 113→136 spread is run-to-run timing of the same stack, not a wall claim.

## Docs (MEASURED diff)

- `docs/STATUS.md`: the `== -1` model replaced by the P-0056 verdict, "10 handled AV events" replaced
  by "one fatal event (6 VEH + 4 UEF lines)", the `Next` entry re-scoped to the List-object shape.
- `SKILL.md`: new measured contract for the title's command stream (`IMG+0x56a20`: `+0x18` cursor,
  `+0x28` end, `+0x140/+0x141/+0x143`, grow `[[obj]+0x70]`, no `0`/`-1` check, `-1` = CR2 residue);
  the larp source lines split into REPORTED (larpcity = current address, external check not repeated
  here) and MEASURED (`gamingwithhomie/larp @ 84241f6`, the commit all PRECEDENT references use).

## Not done, on purpose

P-0057 is not attempted in this step. Its tree (V1 "return 0 instead of -1") has no object: P-0056
measured that no `-1` is written and no consumer checks it. A shape-compatible List handle (writable
16-byte record stream + grow entry) is a new object type, needs a default-OFF flag and ≥5/5 A/B
runs, and the records it would capture look like GPU type-1 register writes — dropping them must be
labelled as such. No fake fix, no phase tag, E1K stays OPEN.
