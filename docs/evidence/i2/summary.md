# I2 — correlate the named ERROR texts with our paths (MEASURED, root NOT proven)

## Static correlation

- `id=0x257` / `0x2d4` / `0x27e` (CreatePlacedResource layout) are produced by our own
  translation at `devwrap.rs:3998-4005`: when `RTC_SLOT85_LAYOUT=swizzle`, a cross-adapter heap,
  console layout `UNKNOWN(0)` and a non-buffer dimension, we overwrite the PC layout field with
  `D3D12_TEXTURE_LAYOUT_64KB_STANDARD_SWIZZLE (3)` unconditionally. The debug layer text says
  that value is illegal with MSAA `Count=4`, with RTV/UAV flags, and on devices where
  `StandardSwizzle64KBSupported == FALSE`. This is a faithful match of the INFOQ argument text,
  **not** a proof that it causes `DEVLOST`.
- `id=0x372` (compute PSO / root signature mismatch) is correlated with our compute-PSO
  translation (`RTC_DEV_COMPUTE_PSO=1`, `RTC_DEV_COMPUTE_PSO_SUBSTITUTE=0x9568`) which creates PC
  compute PSOs from console blobs and a translated root signature. The substitute is RT-only and
  is not dispatched through our `EXEC` wrapper (H2 measured no `EXEC` events).

## A/B causality tests on the production stack (NO debug layer)

| test | command | result |
|---|---|---|
| remove swizzle translation | `-NoSwizzle -DiagDevWatch` | `DEVREMOVED ... reason=0x887a0001` and `DEVLOST` still occur, `survival_ms=23422`, `0x2474606` x13. Excerpt: `noswizzle-devlost.txt`. |
| remove compute PSO translation | `-NoComputePso -DiagDevWatch` | no firsttick at all; early `IMG+0x247af2d` wall, so this is NOT a valid A/B for the device-loss phase. Excerpt: `nocomputepso.txt`. |

**MEASURED:** swizzle is not sufficient to explain the loss (the loss repeats with the old
layout). **MEASURED:** the compute-PSO path is required to reach firsttick, so removing it cannot
serve as the OFF control for `0x887a0001`. Neither test produced a causal verdict.

## Verdict

No V-DESC / V-VA / V-PSO / V-0x23 verdict is established. The named invalid calls are real
(MEASURED by INFOQ) but the debug layer removes the loss endpoint, while removing the suspect
translations either leaves the loss intact or prevents the tested phase entirely. Per AGENTS.md
§5 ("a fix without a verdict is a guessed fix"), no I3 gate or code change is written. Next
measurement must preserve the production loss endpoint while observing the invalid call —
e.g. a per-call slot/arguments ring dumped at `DEVLOST` on the unperturbed stack, or a fully
local PC probe of the named create with the exact measured desc.
