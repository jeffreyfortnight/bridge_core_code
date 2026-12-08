# J1 — PC-call ring on the production stack (MEASURED, verdict PARTIAL)

## Instrument (DIAG, default OFF, no production change)

`RTC_DIAG_PC_RING` (`-DiagPcRing`) adds two lock-free atomics-only rings written inside
`log_call` and inside the overridden create entry points (overrides bypass `fwd_common!`):

- 1024 entries of `encoded slot, a0..a3, t_ms` — the ordinary PC-call ring;
- 64 create-family entries with a **call-time** copy of 56/20/24 desc bytes — a view flood
  (`0x12`/`0x13`) pushes 1000+ entries in one millisecond and evicts creates from the big ring;
  a dump-time dereference returned all zeros (MEASURED `j1-pcring4`), hence the snapshot.

Dumped once at `DEVLOST` (watchdog) and once at the `IMG+0x2474606` VEH. `verify.ps1` ALL PASS
including two new ring unit tests (`verify.log`). No return value, out-param or title object is
modified. Debug layer OFF in every run; the endpoint stayed `IMG+0x2474606`.

## Runs

Five bounded, strictly serial runs under D0 preflight/cooldown/series-cap; the first two had
the simple 1024 ring, run 3 added a create ring but no override notes, runs 4-5 have the full
instrument. Run 5 (pid 6340, `j1-pcring5`) is the authoritative capture:

- `E1K firsttick t_ms=18939125`
- `DEVREMOVED at=IMG+0x2474606 reason=0x887a0001 t_ms=18961812`
- `DEVLOST t_ms=18962375 reason=0x887a0001`
- `survival_ms=23250`, `0x2474606` x13, every other regression guard 0.

Full dumps: `pcring-run1.txt` .. `pcring-run5.txt`; decoded create entries:
`pcring-run5-analysis.txt`.

## What the ring actually shows (MEASURED)

- The last 64 PC device calls before `DEVLOST` are dominated by
  `DEV(0x12) CreateShaderResourceView` / `DEV(0x13) CreateUnorderedAccessView`, all at
  `t=18961812` — the same millisecond as `DEVREMOVED`, i.e. reporters at the loss instant.
- The last create-family entry in the dedicated ring is slot `0x85` at `t=18961812`, entered
  **after** the int3: its real create returns `hr=0x887a0005` (device already removed). Its
  call-time desc snapshot is `[dimension=1, width=4096, format=0, layout=1, flags=4]`, the
  familiar D4a fallback shape. It is a reporter, not the cause.
- In the typed log, the line immediately before the `IMG+0x2474606` int3 is
  `OBJ QUEUE slot=0x23 off=0x118 past measured PC vtable -> E_NOTIMPL`
  (console `ExecuteCommandLists2X`). No PC device call occurs between that line and the wall.

## Verdict

**MEASURED:** the unperturbed production stack loses the device with no invalid PC device call
visible in our 1024-call ring. The only candidate immediately before the wall is the `0x23`
`E_NOTIMPL` path / a title-side direct resource call that our device ring cannot see. This is
consistent with (but does not prove) V-DIRECT: the loss is raised outside our device forwarder.
**MEASURED:** early `CreateComputePipelineState`/`CreatePlacedResource` info-queue errors from I1
are not temporally related to the ~23 s loss; they are not the cause of this wall.

J1 DoD is **only partly met**: a candidate was named on the production stack, but no invalid
PC call with a measured bad desc was causally tied to `DEVLOST`. Per AGENTS.md §5, no gated fix
is written. J2 (resource/heap vtable wrapping) is the next measurement, but it must be done
with the full console inline-state region or it would corrupt the heap (AGENTS.md §6); a simple
PC submit for `0x23` stays refuted by D4b.
