# I1 — continuous info-queue drain (MEASURED, verdict PARTIAL)

## Instrument
`RTC_DIAG_DEV_WATCH` + `RTC_D3D12_DEBUG=2` (`-InfoQ -DiagDevWatch`) now drain the live PC
`ID3D12InfoQueue` every 200 ms BEFORE the watchdog reads `GetDeviceRemovedReason`, and once more
after the first loss. All `D3D12_MESSAGE_SEVERITY` CORRUPTION/ERROR messages are logged as
`INFOQ t_ms=... sev=... cat=... id=... seq=... <text>` (caps: 32 lines/poll, 512/run, 64 KiB text).

Slots are the ones already measured by `log_info_queue`: `GetNumStoredMessages`=8,
`GetMessage`=5, `ClearStoredMessages`=4. Offsets in `D3D12_MESSAGE` are parsed by a pure helper
and unit-tested (`infoq_header_tests`): Category@0, Severity@4, ID@8, pDescription@16,
Length@24 (GDKX `d3d12_xs.h:29661-29668`). Breaks are cleared at device creation because
mode 2 is set. `verify.ps1` ALL PASS (`verify.log`, 2 new unit tests included).

## Runs (one launch at a time, D0 preflight/cooldown respected)

| tag | mode | INFOQ ERRORs | DEVLOST | endpoint |
|---|---|---|---|---|
| i1-infoq1 | infoq-debug2 + diag-dev-watch | 54, first `t_ms=16677171`, last `16678375` | NONE | `IMG+0x247af2d` skipped, then UEF `0x87d` at `16678671`; `survival_ms=1093` |
| i1-infoq2 | same | 459, first `t_ms=16783359`, last `16788171` | NONE | `IMG+0x247af2d` skipped, then UEF `0x87d`; `survival_ms=4281` |

Firsttick: run1 `16677578`, run2 `16783890`. Thus the first ERROR text in each run precedes
firsttick by 407 ms / 531 ms. No `DEVLOST` line exists in either run (checked by grep over the
complete typed logs). Excerpts: `infoq-run1.txt`, `infoq-run2.txt`.

## Authoritative texts (MEASURED, debug layer)

1. `ID3D12Device::CreateComputePipelineState: Root Signature doesn't match Compute Shader:
   Shader UAV/SRV/CBV descriptor range (BaseShaderRegister=..., RegisterSpace=...) is not fully
   bound in root signature` — `id=0x372`, severity 1, from init before firsttick.
2. `ID3D12Device::CreatePlacedResource: D3D12_RESOURCE_DESC::Layout is invalid due to
   interactions with other resource properties. ... 64KB_STANDARD_SWIZZLE ... Count is 4` —
   `id=0x2d4`.
3. `ID3D12Device::CreatePlacedResource: D3D12_RESOURCE_DESC::Layout is invalid for the current
   device, because it does not support standard swizzle` — `id=0x257`.
4. `ID3D12Device::CreatePlacedResource: If D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER is set then the
   resource layout must be either ROW_MAJOR or 64KB_STANDARD_SWIZZLE` — `id=0x27e`.

## Verdict

**MEASURED:** the info-queue drain works and names real invalid CPU-side calls by exact text.
**MEASURED:** the debug-layer runs do NOT reach the production device-loss endpoint: both end at
the already-known `IMG+0x247af2d` / `0x87d` perturbation family (PRECEDENT: B4 measured that
`RTC_D3D12_DEBUG=1` moved that wall; mode 2 behaves the same here). Therefore the required
ordering "ERROR text BEFORE DEVLOST" could not be observed and the I1 DoD is **NOT met**.
No ERROR text is claimed as the cause of `0x887A0001`; HYPOTHESIS vs MEASURED stays separate.
No production flag was promoted and no fix was written. GBV was not enabled (heavy perturbation,
and the present blocker is the absence of the loss endpoint, not a missing ERROR message).
