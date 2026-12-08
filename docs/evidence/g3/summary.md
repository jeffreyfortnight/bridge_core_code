# G3 — monotonic mirror: branch A removed, NEW abort path named (MEASURED)

Gate: `RTC_FENCE_MIRROR_MONOTONIC` (default OFF, `-FenceMonotonic` during A/B). Every mirror
write — poller AND signal — goes through `fence_mirror_store`; `monotonic_next` rejects `u64::MAX`
and any regression. Pure unit tests in `verify_gate.log` (`sentinel_never_enters_the_mirror`,
`mirror_never_regresses_but_can_advance`); `verify.ps1` ALL PASS, `flag_lint: OK`.

## A/B attempt (D0: serial, preflight, 30 s cooldown)

- `g3-mon-on1`: gate ON (`CFG RTC_FENCE_MIRROR_MONOTONIC=1` in the typed log), wall
  `IMG+0x2474606=12`, all regression guards 0, `survival_ms=22672`, `e1k=OPEN-fatal`.
- `g3-mon-diag1`: gate ON plus the G2 cold DR. `VERIFYCTX armed ...` is present, but there is
  **no `VERIFYCTX branchA` line**: the DR0 at `IMG+0x4fb0e24` never fired. The wall still hit
  12 times with a different backtrace:

```text
IMG+0x2474606 <- IMG+0x4e9b68d <- IMG+0xba37bd <- IMG+0x248411d <- ...
regs: rbx=0x887a0005 rsi=0x887a0005
```

Exact lines: `new_wall_excerpt.txt`. `0x887A0005` is `DXGI_ERROR_DEVICE_REMOVED`
(Windows SDK `shared/winerror.h:58265`).

## Static name of the NEW path (image READ ONLY)

- `new_caller_ba37bd.txt`: `00ba37b1 call qword ptr [rax+0x40]`; its 32-bit result is kept in
  `ebx` and passed to the validator at `0x4e9b660`.
- `new_branch_4e9b68d.txt`: the validator computes `(hresult + 0x7785fffb) & 0xffffffff`,
  requires it `<= 0x1b`, then `bt ecx=0x08000007, eax`; for `0x887A0005` the index is 0 and bit 0
  is set, so it calls the abort body at `IMG+0x2474500`, which reaches the int3 at
  `IMG+0x2474606`. Return address `0x4e9b68d` matches the live backtrace.

## Verdict

The clamp is **MEASURED effective for its stated target**: G2's branch A is gone under the gate
(armed DR, zero hits), whereas the same DR captured `rdx=-1 [rdi]=-1` without the gate. It is
**NOT a wall fix**: E1k still ends at `IMG+0x2474606` through a device-removed HRESULT. A/B 5/5
was therefore not attempted and cannot be claimed; the gate stays default OFF and unpromoted.
The remaining wall is `IMG+0x2474606 via IMG+0x4e9b68d / DXGI_ERROR_DEVICE_REMOVED`; the origin
of that HRESULT (which object/vtable slot at `0xba37b1`, and why the PC device reports removal)
is UNKNOWN. No fake `S_OK`, no skip-assert added, no quality reduction.
