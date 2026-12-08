# E5 — docs/gate sync and E1k status (MEASURED, 2026-12-08)

Gate: `docs/evidence/e4/verify.log` and `docs/evidence/e2/verify.log` — `verify.ps1` ALL PASS on the
final code state; `flag_lint OK`. No production flag or behaviour changed in E1–E5.

## Checklist

- **E1** (static, image READ ONLY): trigger named as `[result of vtable slot 12] == -1` on a tagged
  bucket object; `0x10a330` = unsigned comparator, not a deleter; verdict V-C for object identity;
  dumps in `docs/evidence/e1/`, commit `5eee091`.
- **E2/E3** (one bounded launch, promoted stack + `-DiagDrainCtx`): verified object's vtable and
  slot-12 function belong to `d3d12_xs.dll` (ours), `[rdi] = -1`; no recent same-thread Release of
  that object in the 16-entry ring; commit `1f144d6`.
- **E4** (3 ON vs 3 OFF, D0 limits): keepalive never removed the wall (0/3 ON), OFF identical;
  the diagnostic gate and its code were deleted; commit `8da3249`.
- No fake `S_OK`, skip-assert or quality reduction. The keepalive leak was diagnostic only and is
  gone; reserve windows and heap cache remain explicit debts in STATUS.
- All closed-wall guards are 0 in every E-series run; `0x2474606` remains visible and is counted
  separately. No new endpoint was invented.
- **E1k NOT tagged**: the only remaining wall is not closed, so the 5/5 PASS campaign was not run.
  The named wall is `IMG+0x2474606` with V-C (source of the `-1` state unknown after V-UAF and
  queue `0x23` were both refuted).

## Docs == code == runner

`RTC_SLOT85_HEAP_FALLBACK=1` is the only new production default from this cycle (D4a). The runner
exposes `-DiagDrainCtx` for the cold dump; `RTC_DIAG_DRAIN_CTX` is DIAG-cold, default OFF, registered
in `docs/FLAGS.md` and listed in STATUS Reproduction controls. `RTC_OBJ_RELEASE_KEEPALIVE` and
`RTC_QUEUE_SLOT23_IMPL` exist nowhere in code, runner or registry. SKILL.md §5 carries the E1–E4
contracts and both refuted hypotheses.

## Next measurement (not a fix)

Name the slot-12 function's RVA inside `d3d12_xs.dll` and the origin of the `-1` state word at the
abort (our forward stub, D3D12Core object reuse, or a title-side container mismatch) with a read-only
cold dump. A gate is written only after that verdict, then A/B 5/5 with an OFF control.
