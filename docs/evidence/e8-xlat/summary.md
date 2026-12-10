# E8 — root-signature flag translation A/B: REFUTED as a no-op instrument

MEASURED 2026-12-10. The `-RootSigXlat` gate added an extra PC flag mask (`0xFFF`) before
`D3D12SerializeVersionedRootSignature`. It is deleted in the verdict commit: the measured calls
never had a bit that the production path did not already strip.

## Header facts (GDKX `d3d12_xs.h`, lines 16674..16812, read only)

`D3D12_ROOT_SIGNATURE_FLAGS` keeps PC bits `0x1..0x800` and adds XBOX/XDXR-only bits
`0x01000000` / `0x02000000`. `D3D12_VERSIONED_ROOT_SIGNATURE_DESC` holds a version plus the
`Desc_1_0`/`Desc_1_1` union; our existing `VersionedDesc` layout is asserted in code
(version=0, desc=8, flags=0x28).

## Cold ROOTDESC census (all three runs)

Every dumped call has `ver=0x2`, `nsamp=0`, `flags=0x03000000`, with `params_ok` equal to the
whole probed parameter array (72/72 for `nparam=3`, 144/144 for `nparam=6`). The existing PROD
`mask_console_flags` already maps `0x03000000 -> 0`; the E8 `0xFFF` mask maps it to `0` too.
The ON path therefore forwards byte-identical flags to the PC serializer: **no differential**.

## Bounds runs (overlay ON, clean production stack otherwise)

| run | wall | firsttick | survival_ms | fatal | guards |
|---|---|---:|---:|---:|---|
| `e8-xlat1` | `IMG+0x247af2d` | 1 | 2656 | 1 | all 0 |
| `e8-xlat2` | `IMG+0x247af2d` | 1 | 2640 | 1 | all 0 |
| `e8-xlat3` | `IMG+0x2474606` | 1 | 37782 | 6 | `2474606=13`, `131a2ad=28` |

1/3 reaches the production endpoint, 2/3 stay on the intermittent `0x247af2d`; no guard moved.
This is not evidence for the flag translation (the paths were identical).

## Verdict and next step

No promotion. The `RTC_ROOT_SIG_XLAT` switch, code branch, FLAGS row and STATUS A/B entry are
deleted. The cold `ROOTDESC` census stays (DIAG-cold, capped at 16 lines/process) because it is a
measured fact source. The root-sig lead is now narrowed: the discriminating input is the **nested
root-parameter structures** passed through verbatim (`pParameters` readable, `nsamp=0`), not the
top-level flags. Next probe must dump/translate those structures; do not reintroduce this gate.
