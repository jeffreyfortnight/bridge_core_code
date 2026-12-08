# F4 — docs/gate sync and E1k status (MEASURED, 2026-12-08)

Gate: `docs/evidence/f3/verify.log` — `verify.ps1` ALL PASS on the final code state; `flag_lint OK`.
No production flag or behaviour changed in F1–F3.

## Checklist

- **F1** (static, no game): MAP + GDKX + source named slot 12 as `objwrap::fence_get_gpu_address`,
  Kind=Fence, console contract `GetGpuAddressX` (commit `738b9ed`).
- **F2** (one bounded launch + local PC probe): in-game `kind=2`, `slot12_rva` resolves to the same
  function; `-1` is written by `mirror_poller` because PC `GetCompletedValue` on the title's shared
  fences returns `u64::MAX`; fresh local PC fences return 0/7 with slots 8/10 correct
  (commit `b735a36`).
- **F3** (3 ON + 1 diagnostic): a gated mirror-sentinel fix kept the mirror valid (`0x356`) but the
  wall stayed 12/12; the `rdi` snapshot at the int3 is clobbered by the abort reporter. The gate and
  code were deleted (commit `07f07b1`).
- No fake `S_OK`, skip-assert or quality reduction. The suppress-gate leak/fix does not exist;
  reserve windows, heap cache and VA mismatch remain explicit debts in STATUS.
- All closed-wall guards are 0 in every F-series run; `0x2474606` remains visible and counted.
  No new endpoint was invented.
- **E1k NOT tagged**: the wall is not closed, so the 5/5 PASS campaign was not run. The named wall
  is `IMG+0x2474606` with V-C for the actually compared value.

## Docs == code == runner

`RTC_SLOT85_HEAP_FALLBACK=1` remains the only new production default (D4a). The runner exposes
`-DiagDrainCtx` and `-DiagFenceTrace`; both are DIAG-cold, default OFF, registered in
`docs/FLAGS.md` and listed in STATUS Reproduction controls. `RTC_FENCE_GPUADDR_FIX`,
`RTC_OBJ_RELEASE_KEEPALIVE` and `RTC_QUEUE_SLOT23_IMPL` exist nowhere in code, runner or registry.
SKILL.md §5 carries the F1–F3 contracts, the MAP-resolve method, and all three refuted hypotheses.

## Next measurement (not a fix)

Capture the value compared at `IMG+0x4fb0b4c` **before** the abort thunk runs (cold and read-only),
or otherwise name a different trigger. Reading `rdi` at the int3 is proven unreliable. A gate is
written only after that verdict, then A/B 5/5 with an OFF control.
