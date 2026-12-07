# P-0059 — console-shaped command list (`put/limits = 0` → out-of-line)

Verdict: **`IMG+0x56b69` CLOSED** (5/5 ON requirement exceeded: 7/7 ON runs, no AV at the wall,
run goes past the previous point). **E1k stays OPEN**: every ON run now stops at
`IMG+0x5707b8c`, a title-side null-lookup assert (named below). `RTC_DEV_CMDLIST_LAYOUT` stays
default OFF.

## Gate

| Check | Result | Artifact |
|---|---|---|
| `tools/verify.ps1` | ALL PASS (rtc build+test, 7 proxy module tests, proxy DLL build, `check --exe`) | `docs/evidence/p-0059/verify.log` |
| unit tests for the new object | header offsets, `put == 0` invariant, `unwrap/aux/release/GetType/QI` for List, foreign IID rejected, non-list regression | `gfx_x` test run inside verify.log |

## A/B (bounded runner, cooldown, preflight ≥ 12 GiB)

A (OFF, old 0x38-byte `ObjWrap`):

| pid | wall | duration | `av_56b69` |
|---|---|---|---|
| 22928 | `IMG+0x2474ce1` | 16.6 s | 0 |

The OFF leg did **not** reproduce `0x56b69` this session; the last OFF reproduction is P-0056
pid 7556 (`IMG+0x56b69`, 26.62 s, `docs/evidence/p-0056/`). OFF has at least two earlier walls
(`0x2474ce1` this run) and is not a stable control by itself.

B (ON, `RTC_DEV_CMDLIST_LAYOUT=1`, same flag stack):

| pid | wall | duration | `av_56b69` |
|---|---|---|---|
| 5008 | `IMG+0x5707b8c` | 31.67 s | 0 |
| 10704 | `IMG+0x5707b8c` | 31.33 s | 0 |
| 13232 | `IMG+0x5707b8c` | 28.93 s | 0 |
| 10072 | `IMG+0x5707b8c` | 28.83 s | 0 |
| 17044 | `IMG+0x5707b8c` | 28.96 s | 0 |
| 11380 | `IMG+0x5707b8c` | 28.96 s | 0 |
| 9932 | `IMG+0x5707b8c` | 29.49 s | 0 |

Only pid 9932 kept a typed log (`typed_excerpts.txt`); the earlier typed logs were cleaned from
`%TEMP%` between runs, so their slot counts are not preserved.

Per-run `summary.txt` in `p-0059-b`, `p-0059-b1` … `p-0059-b5`, `p-0059-c`. Every ON run has
`slot25=0 slot25_fail=0 int3_344196=0` and dies **later** than the 26.62 s point where P-0056
measured `0x56b69`.

## What the ON log shows (pid 9932, `typed_excerpts.txt`)

* 625 `CreateCommandListX` calls wrapped with `layout=console`; the title then calls the object
  through the function table: `OBJ LIST slot=0xe off=0x70 rcx=… rdx=0x5 r8=0x5 r9=0x21`
  (5 calls) — `Dispatch` arrives as a **table call with arguments**, which is criterion B.
* slot histogram of table calls: `0x9`×678, `0x92`×137, `0x22`/`0x32`/`0x46`×78, `0x14`/`0x30`/
  `0x24`×52, then long tail. Slots past the PC header table return `E_NOTIMPL` (logged as
  `high_slot LIST slot=… -> E_NOTIMPL`) and are **not** claimed to be correct.
* guards: `1d52fa1=0 555e3b1=0 f2cc4b=0 6eb888=0`, `PAGENUM unaligned=0`, `sentinel=0`,
  `at=IMG+0x56b69=0`.
* `E1K firsttick` at line 15 077 of 166 779, 18 tids after it, then the fatal assert at
  line 151 414 → `tools/scratch/e1k_probe.py` says E1k OPEN.
* The 10 `6eb888` lines seen once in pid 17044 did **not** reproduce (0 in pid 9932); the
  skip-assert path is not implicated.

## Next wall: `IMG+0x5707b8c` (named, cause UNKNOWN)

```
VEH bt: PROXY+0x8354 <- NTDLL <- NTDLL <- NTDLL <- IMG+0x5707b8c <- IMG+0xcc2673
        <- IMG+0x1d962f5 <- IMG+0xcc397f <- IMG+0x570627f <- IMG+0x5705c0d
        <- IMG+0xcba7f1 <- IMG+0x56fdc26 <- IMG+0x63e78 <- IMG+0x4eaa05a
        <- IMG+0x221c29c <- IMG+0x2215eca <- KERNEL32 <- NTDLL
regs:   rip=IMG+0x5707b8c rax=0x0 rcx=0x18c80002a90 rdx=0x18c993256f0
        rbx=0x0 rbp=0x48 rsi=0x0 rdi=0x46122fe41a
MEM rcx: ff 00 00 00 00 00 00 00 | d8 02 00 00 00 00 00 00 | 00 …
```

`0x5707b8c` is an `int3` trap: the lookup key `rsi = 0`, the lookup result `rax = 0`, and the
container at `rcx` starts with `{0xff, 0x2d8}`. The stack contains **no PROXY frame** (only the
VEH's own trampoline at the top), so nothing in the proxy is on the failing call path.
Independence from the new layout is UNKNOWN: with ON this is simply the first wall after the old
one. Falsifiable test: once `0x5707b8c` is understood, an OFF run that reaches it would show it is
pre-existing; today no OFF run gets that far.

## Not claimed

* No image write, no fake `S_OK`: every new path is behind `RTC_DEV_CMDLIST_LAYOUT`, default OFF.
* Console-only vtable slots with no PC mapping still return `E_NOTIMPL` (honest failure, logged).
* E1k gate (`≥ 2 s` past `E1K firsttick`, all threads) is not measurable from a log without
  wall-clock stamps; it stays OPEN.
