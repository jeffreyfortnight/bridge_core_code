# F2 — source of the `-1` fence sentinel (MEASURED, 2026-12-08)

One bounded launch on the promoted stack: `-Tag f2-fence -DiagDrainCtx -DiagFenceTrace` (pid 25068,
`load_before=17`, `firsttick=1`, `survival_ms=22266`, all closed-wall guards 0, `0x2474606=10`,
`e1k=OPEN-fatal`). Both DIAG flags are cold and default OFF. Gate: `verify.log` — `verify.ps1` ALL
PASS. Raw lines: `f2_dump_25068.txt`, `fence_minus1_trace.txt`.

## In-game verdict (read-only dump)

```
F2 verified=0x264adf91b00 module_base=0x7ffdc5d90000 slot12_rva=0x3ac20
   magic=0x52544f424a570002 kind=2 real=0x264ae207b60
   real_vt=0x7ffdc0e875c0 real_owner=D3D12Core.dll aux=0x2653cf79e30 mirror=0xffffffffffffffff
```

`slot12_rva=0x3ac20` resolves in the freshly built MAP to `objwrap::fence_get_gpu_address`;
`kind=2` is `Kind::Fence`; `magic` high bits equal `MAGIC_BASE`. F1 is confirmed **in game**, not
only statically. `verified` is our Fence wrapper; `real` is a valid PC fence object from
`D3D12Core.dll`; `aux` is the CPU mirror and already holds `-1` when the abort fires.

## Source of `-1`

`fence_minus1_trace.txt` (2436 identical-pattern writes in the run, all from the same source):

```
FENCE -1 WRITE src=poller real=0x264ae207b60 value=0xffffffffffffffff \
    real_completed=0xffffffffffffffff tid=24820
```

- **V-FENCE, MEASURED source**: `mirror_poller` stores `fence_completed(real) == u64::MAX` into the
  mirror. `set_fence_mirror` (the signal path) never wrote `-1`; there are zero
  `fence slot=0xa Signal` calls in the run.
- MEASURED: all five PC fences created with `initial=0 flags=0x1` (log lines 125/140/143/146/149)
  return `u64::MAX` from `GetCompletedValue` during polling. Their vtable pointer is the same as
  the one a fresh local PC fence gets.

Local controlled probe (`tools/scratch/fence_probe.rs`, `fence_probe.log`, no game, no proxy):

```
D3D12CreateDevice hr=0x0
CreateFence(flags=0x1) hr=0x0 fence=... vt=0x7ffdc0e875c0
GetCompletedValue before=0x0 Signal(7) hr=0x0 after=0x7
CreateFence(flags=0x0) hr=0x0 ... before=0x0 after=0x7
```

So PC slot 8 (`GetCompletedValue`) and slot 10 (`Signal`) are correct, and a fresh fence never
returns `-1`. The in-game `u64::MAX` therefore comes from a **stale/invalid real fence object**
that our mirror poller keeps reading — not from a wrong vtable slot, and not from our `Release`
(keepalive A/B already refuted that path). Root cause of that object's state is UNKNOWN; what is
measured is that our translation layer propagates an invalid sentinel into the console-visible
fence value, and the title aborts on it.

## Verdict / next

`-1` is sourced by `mirror_poller`, not by the signal path. A targeted, default-OFF gate may suppress
only the invalid `u64::MAX` store (the console fence contract has no `-1` value); this is a
translation fix for the sentinel, with the stale-object root cause left as a documented debt.
No quality reduction, no fake success: the mirror stays at its last valid value (initially 0), and
the run still fails honestly if another endpoint appears.
