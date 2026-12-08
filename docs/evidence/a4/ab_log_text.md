# A4 — endpoint check (MEASURED)

Question: did the A4 label change (a longer `DEV slot=0x85 …` dlog line, emitted once per placed-resource
create) move the terminal endpoint? `dlog!` formats and writes a file line on every call, so its length is
executable cost on a hot-ish path.

| Run | Build | `DEV slot=0x85` line | Endpoint | placed | committed |
|---|---|---|---|---|---|
| a1-sanity2 (pid 30484) | A1 | old (pre-A4) | `IMG+0x5707b8c` | 224 | 155 |
| a2-sanity (pid 4328) | A2 | old (pre-A4) | `IMG+0x5707b8c` | 224 | 155 |
| a4-sanity (pid 9168) | A4 | **new, longer** | `IMG+0xabfe1b` | 226 | 162 |
| a4-sanity3 (pid 14128) | A4 | **old, byte-identical to A2** | `IMG+0xabfe1b` | 226 | 162 |

Verdict: the log-text change is REFUTED as the cause. With the pre-A4 string restored (a4-sanity3) the
endpoint stays at `IMG+0xabfe1b` with the same placed/committed counts. The last three runs, which have no
executable difference from a2-sanity, all end at `IMG+0xabfe1b`; the endpoint is therefore not stable
run-to-run and depends on machine/run state, not on the last commit. Closed-wall guards are 0 in every run
(`1d52fa1 555e3b1 f2cc4b 6eb888 51fbd71 344196 56b69`), so nothing regressed.

Follow-up (audit-final, pid 11348, same binary): the endpoint came BACK to `IMG+0x5707b8c` with 224
placed. Over seven runs the split is 4x `IMG+0x5707b8c` (224 placed) / 3x `IMG+0xabfe1b` (226 placed),
which settles it: the fork is run state, not code.

`IMG+0xabfe1b` backtrace (pid 29824, typed log): `IMG+0xabfe1b <- IMG+0x193e142 <- IMG+0x34c001 <-
IMG+0x14a6351 <- IMG+0x14a6252 <- IMG+0x14a61b6 <- IMG+0xf7db62 <- IMG+0xf7c8c1 <- IMG+0xcc1f00 <-
IMG+0x570009b <- IMG+0xcba84a <- IMG+0x56fdc26` — a sibling of the `IMG+0x34beb0` create wrapper named in
P-0061, i.e. the same "failed create -> int3" family, one create earlier in the chain.

The longer label was therefore reverted: the knowledge lives in the comment above the line, the emitted
string stays byte-identical, and A4 changes no executable behaviour.
