# D3 — per-thread ring on the wall thread (one run, MEASURED)

Run `d3-ring` (pid 2976), default stack + `-DiagPsoThread` (the ring is DIAG-hot and OFF in
production). `load_before=20`, endpoint `IMG+0x5707b8c`, `survival_ms=12750`, guards 0 except
`5707b8c=12`, `reserve_windows=1`. Gate: `verify.log` ALL PASS.

## What the ring recorded (tid 7836, the wall thread)

```
[1/8] slot=0x85 hr=0x0 out=0x293def13410
[2/8] slot=0x12 hr=0x0                      GetTimestampFrequency
[3/8] slot=0x85 hr=0x0 out=0x2940781c8f0
[4/8] slot=0x12 hr=0x0
[5/8] slot=0x13 hr=0x0                      GetClockCalibration
[6/8] slot=0x13 hr=0x0
[7/8] slot=0x13 hr=0x0
[8/8] slot=0x6c hr=0x7fffffff out=0x2000000  GetResourceAllocationInfo — left PENDING
```

Then the int3 at `IMG+0x5707b8c` on that thread.

## The failing create (text log, same window)

Create #380 is a **3D 2048x8192 R16_TYPELESS texture** (`desc words=[3,0,0,0,800,0,2000,10001,
35,1,0,0,800002,0]`, i.e. dimension 3, format 53, flags 0x800002 → `&0x1FF` = DS) placed at
`va=0x29a0a520000` inside a **fresh reserved** region:

```
alloc_base=0x295dd810000 region_size=0x1d32f0000 (7.3 GiB) protect=0x0
reserve commit 64K at 0x29a0a520000 -> ok (RESERVE_WINDOWS n=1)
OpenExistingHeapFromAddress hr=0x80070057 heap=0
```

D1 explains it exactly: the PC heap open needs the **whole** 7.3 GiB region committed; a 64 KiB
window is not enough, and committing 7.3 GiB is not acceptable. This is the W-heap wall, same
thread, immediately before the trap.

## Verdict

- **W-heap `0x5707b8c`: cause MEASURED** — a fresh 7.3 GiB reserved console region, heap open
  refuses, the title's create gets 0, then slot 0x6c (GetResourceAllocationInfo) is left pending and
  the wrapper hits its int3. The committed fallback (D4a) targets exactly this.
- **Caveat, honest:** the failing #380 itself is not in the ring because that early return had no
  note; the ring shows the last *successful* 0x85 (#379) and then 0x6c. A note was added at the
  heap-open failure after this run, so the next run proves the failing create in-ring too.
- **W-fatal `0x2474606` did not appear** in this run (1/5 endpoint); its causality remains V-C from
  D2, to be measured when it reproduces.
- Queue slots appear in the ring (0x12/0x13), so the extension works; slot 0x23 was not called on
  this thread in this run.
