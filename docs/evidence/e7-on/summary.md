# E7 — environmental A/B, overlay/capture ON half

MEASURED 2026-12-10 after reboot (free commit ~48 GiB). Three clean production runs, one at a
time, preflight >= 12 GiB, 60 s kill, cooldown. The runner warns about `nvcontainer` and `RTSS`
processes before every launch.

| run | wall | firsttick | survival_ms | fatal | exit | guards |
|---|---|---:|---:|---:|---|---|
| `e7-on1` | `IMG+0x247af2d` | 1 | 2094 | 0 | `0xc0000374` (heap corruption) | all 0 |
| `e7-on2` | `IMG+0x247af2d` | 1 | 2000 | 7 | `0xc0000005` (AV) | all 0 |
| `e7-on3` | `IMG+0x247af2d` | 1 | 3282 | 5 | `0xc0000409` (fail-fast) | all 0 |

## Cold injector census

`typed-extract.txt` in each run contains `INJECTOR` lines for `rtsshooks64.dll`, `nvldumdx.dll`
and `nvspcap64.dll` (with module bases/sizes). The lines repeat because each loaded proxy module
calls `ensure_init` once; that is expected for a cold census, not a per-call cost.

This answers A2 from `docs/evidence/verdict-audit/summary.md`: `nvspcap64` was previously seen only
in one VEH backtrace because old evidence filtered almost everything else; the cold census shows
it is present in **all three current runs**. RTSS and NVIDIA capture are constant environmental
factors on this machine, not occasional visitors.

`e7-on2`/`e7-on3` also carry AV/heap lines near `D3D12SerializeVersionedRootSignature`, consistent
with the root-sig lead, but no causal claim is made here.

## Status

E7 is **not complete**: the OFF half requires the owner to disable NVIDIA In-Game Overlay
(NVIDIA App → Settings → In-game overlay → Off) — his machine action, asked once. Verdict rule:
3/3 ON vs 3/3 OFF with identical production stack; if the flip disappears only with OFF, the
environmental remover is NVIDIA capture, and the choice is either document "overlay OFF" as a
requirement or make the translated calls overlay-safe; no layer fix without measured causality.
