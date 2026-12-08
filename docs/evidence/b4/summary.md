# B4 — the next wall after the two create-contract fixes

## Current wall: `IMG+0x14a6390` (OPEN, MEASURED)

`fn_14a6330.txt`: `call IMG+0x5204e60; test rax,rax; je int3` — another create-wrapper failure, the
same shape as `IMG+0x5707b8c` but on a different create path. The stack is
`IMG+0x14a6390 <- 0x14a6252 <- 0x14a61b6 <- 0xf7db62 <- 0xf7c8c1 <- 0xcc1f00 <- 0x570009b`.

The last typed lines before it (`window_31556_14a6390.txt`, MEASURED, pid 31556):

    DEV slot=0x6c alloc2 pc POISON ... -> model fallback (RTC_ALLOC2_NO_POISON=1)
    DEV slot=0x6c alloc2 model ... size=0x6c0000 align=0x10000 pc_poisoned=true
    DEV slot=0x85 (#389) REAL CreatePlacedResource hr=0x80070057 res=0x0
    DEV slot=0x85 (#389) texture dim=3 768x768 samples=1 placed hr=0x80070057 -> committed state=0x8 hr=0x80070057 res=0x0

So slot 108 was translated honestly, slot 133 then reached the PC, and the PC itself refused both
the placed and the committed creation of a 3D texture (`R16_TYPELESS`, depth 6, flags 0x6). The
title's create returns 0 and the caller hits int3. The exact invalid field is **UNKNOWN**: D3D12
debug layer moves the fatal to `IMG+0x247af2d` (18 s, placed=3), so it gives no verdict here.

`pso_thread_wall_9948.txt` (DIAG ring, pid 9948, tid 31120) ends with
`[8/8] slot=0x85 hr=0x80070057 out=0x0` immediately at the wall — same-thread causality CONFIRMED.
There is no slot 0x56 in that ring either.

`0x5707b8c` did not simply vanish with `RESERVED_OK` alone: `window_29660_5707b8c.txt` (pid 29660)
shows `accepted RESERVED ... protect=0x0` followed by
`OpenExistingHeapFromAddress hr=0x80070057 heap=0x0`. That is why `RTC_SLOT85_RESERVE_COMMIT` was
added: commit one 64 KiB window before the heap open. With all three gates ON that endpoint is 0
in every clean run.

## B0 hang: now named (MEASURED)

- `b3-off-control` (pid 28924): fatal + `exit=killed`; the runner's 60 s kill won the race against
  the launcher's own 60 s wait, so no dump was written. The launcher's wait is now 5 s shorter than
  the runner's cap (`RTC_RUN_TIMEOUT_S = TimeoutSec - 5`).
- `b4-on2` (pid 30288): `RUN_TIMEOUT after 55s`, `HANG dump ... threads=89`, `run_timeout hang_threads=89`;
  `hang-30288.log` is committed with the run. The fatal thread (tid 11640) has Win32 start
  `0x7ff6c9a95ea0` = `IMG+0x2215ea0` (image base `0x7ff6c7880000`), a generic title worker thunk
  (`hang_tid11640_start.txt`); many of the 89 threads share that start. The earlier HYPOTHESIS
  "audio-bridge worker or frame-clock wait" is not supported by the start address alone. No fix
  is written: the cause of the post-fatal non-exit is still UNKNOWN.

## Refuted attempts (no fix left in the tree)

- Swizzle layout (`-NoSwizzle`): same wall, same guards.
- Drop `ALLOW_DEPTH_STENCIL` (flags 0x6 -> 0x4): early `0xC0000005` at `IMG+0x14a6639`, placed=1,
  no firsttick — regression.
- Drop `ALLOW_UNORDERED_ACCESS` (flags 0x6 -> 0x2): no change to the wall.
- D3D12 debug layer: different early fatal, no validation verdict for this desc.

## Next

Name the exact invalid field of the committed 3D-texture desc by a controlled PC probe (static /
local device validation), then gate a translation only with a measured verdict. E1k stays OPEN:
the last five clean ON runs all have `fatal > 0`, `survival_ms ~13-14 s`, `e1k=OPEN-fatal`.
