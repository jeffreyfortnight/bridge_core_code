# P-0051 — XG contract fix: 5/5 production, terminal hash wall CLOSED

## Change (all gates default OFF; baseline stack unchanged)

* `RTC_XG_COMPUTER=full` selects a 14-slot table with:
  * header-correct return kinds: slots 3..6 (UINT64) return `0`, not `0x80004001`;
  * slot 2 `GetResourceLayout` fills the `xg_xs.h` structures from our descriptor;
  * `XG_PACKED_MIP_DESC` split: `NumStandardMips=1`, `NumPackedMips=8` for the
    measured `256x256x32, 9 mip, fmt 83` producer, instead of `9/0`; only the
    standard mip is exposed as a subresource tiling; packed tile count/start are
    derived from the same plan, never invented;
  * exact DXGI format bytes + clean-room addrlib thin-block aspect (P-0048 rule).
* `RTC_XMEM_SCATTER_MIXED=1` handles a mixed physical-page array by reusing the
  existing per-element map/unmap path (zero page = unmap). Sustained failure is
  still honest with `SCATTERFAIL`; OFF preserves the P-0033 refusal.
* `tools/repro_p0050.ps1` has `-XgFull` / `-XgMixed`; one run at a time, no DR.

## MEASURED shape that forced the second gate

* `tools/repro_p0050.ps1 -Runs 1 -Tag p-0051-shape -XgFull`:
  `SCATTERSHAPE kind=Mixed pages=170 zero=149 nonzero=21 first_nonzero=Some(85)`.
  The array was read from the title, never modified. `ArrayKind::Mixed` was
  previously refused in `plan_scatter`, producing `gle=87` and 11 VEH events at
  `IMG+0xf2cc4b`. `plan_scatter_ex(..., true)` maps the nonzero entries and
  unmaps the zeros with the same per-page loop.

## MEASURED — 5/5 production, `full+mixed`

Command: `tools/repro_p0050.ps1 -Runs 5 -Tag p-0051-fix -XgFull -XgMixed`.

| run | pid | endpoint | `51fbd71` | `f2cc4b` | `1d52fa1` | `555e3b1` | `6eb888` | sentinel | placed | committed | scatter `ret=1` | firsttick | PAGENUM unaligned |
|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 6668 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 32 | 1 | 0 |
| 2 | 28652 | `IMG+0x56b69` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 31 | 1 | 0 |
| 3 | 3664 | `IMG+0x56b69` | 0 | 0 | 0 | 0 | 0 | 0 | 24 | 48 | 31 | 1 | 0 |
| 4 | 26400 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 31 | 1 | 0 |
| 5 | 16956 | `IMG+0x344196` | 0 | 0 | 0 | 0 | 0 | 0 | 63 | 66 | 32 | 1 | 0 |

`XG_POISON` 0 in all runs. `tools/verify.ps1` -> ALL PASS after the final build
(6 rtc tests, 300+ proxy module tests, 7 DLLs, `check --exe` 0 missing imports).

**Closure**: the named wall `IMG+0x51fbd71` went 6 -> 0 in 5/5 with the fix
stack. This upgrades the P-0050 HYPOTHESIS to MEASURED cause: the packed-mip
contract was sufficient for that assert. E1k is **still OPEN** — no ≥ 2 s
all-thread survival was measured.

## New endpoints, recorded not closed

* `IMG+0x344196` (3/5, int3, 7-11 handled events): in the same descriptor
  family, reachable from `IMG+0x51fbdb5`; a separate assertion after the
  consumer now returns true. Disassembly not yet performed.
* `IMG+0x56b69` (2/5, handled AV read at `0xffffffffffffffff`, 6-10 events):
  a later D3D12/object path; the previously UNKNOWN `0x56` area. Not diagnosed
  here, not skipped.
* Run 3 ended with exit code 4 and fewer placed/committed calls, showing the
  endpoint is not bit-reproducible; all regression guards were still zero.

## Measurement lesson

The first `-XgFull` launch used stale `proxy-out` DLLs (built before P-0051)
and ran `mode=Legacy`, hitting `IMG+0xf2cc4b` with 11 events. It is NOT evidence
against the fix. `tools/verify.ps1` (which rebuilds the DLLs) was run before all
recorded series. No image was patched and no skip-assert was added.
