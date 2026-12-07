# P-0050 — все методы XG-компьютера и provenance `rcx` в `IMG+0x3441f0`

Image opened read-only. All RVAs are image-relative. No fix in this step.

## 1. What was run (MEASURED)

* `tools/verify.ps1` -> `ALL PASS` (before the launch): 6/6 rtc tests, 300/300 proxy
  module tests, 7 DLLs built, `check --exe` 0 missing imports.
* `tools/repro_p0050.ps1 -Runs 1 -Tag p-0050-diag -Trace`: one diagnostic launch,
  pid 12008, exit `-2147483645`, endpoint `IMG+0x51fbd71`, 6 distinct events,
  `RTC_DIAG_XG_TRACE=1`, no DR arming. `commit.csv` here.
* `tools/disasm.py <image> 0x3441f0 --count 170`, `... 0x51fb700 --count 170`,
  `... 0x51fba80 --count 120`, `--xref 0x3441f0`: outputs kept as
  `static_3441f0.txt`, `static_callsite.txt`, `static_hash_call.txt`, `xrefs.txt`.
* `trace_excerpt.txt`: the last tiling call and the following int3, plus the two
  `GetResourceLayout` calls.

## 2. Which XG slots the title actually calls (MEASURED, 261 calls in one run)

| slot | name | return kind | calls | our return |
|---:|---|---|---:|---|
| 1 | Release | ULONG | 91 | 0 |
| 2 | GetResourceLayout | HRESULT | 2 | `0x80004001` (E_NOTIMPL) |
| 8 | CopyIntoSubresource | HRESULT | 137 | `0x0` |
| 10 | GetResourceTiling | HRESULT | 31 | `0x0` |

Slots 0, 3..7, 9, 11..13: **0 direct calls** in this run. Therefore:

* The UINT64 poison (`E_NOTIMPL` returned as a byte count) is a **confirmed
  contract defect** from `xg_xs.h`, but it is **not on this wall's path**: UINT64
  slots 3..6 are never called here. `XG_POISON` lines: 0.
* The two slot-2 calls return E_NOTIMPL honestly; no evidence in this run that
  the title reads the unfilled `XG_RESOURCE_LAYOUT` despite the HRESULT.

## 3. `rcx` and the `0x10` bit (MEASURED, static disassembly; DR deliberately not used)

`IMG+0x3441f0` starts with `test byte ptr [rcx+0xc], 0x10; je 0x344382`.
The only direct caller is the cold block at `IMG+0x51fbbae` (xref: 1; no direct
branch instructions — the block is entered from `0x51fb8ed jne 0x51fbbae`).
In the same function:

* `IMG+0x51fb7ec lea rbx,[rsp+0x82]`; `IMG+0x51fb864 lea rcx,[rbx]`;
  `IMG+0x51fb8ed` jumps with `rcx = rsp+0x82` still pointing at that stack struct.
  It is the **title's own local texture-descriptor buffer**, not our `Computer`
  object and not a layout buffer we allocate.
* `IMG+0x51fb8b6 mov [rbx+0xc], al` writes `al = (old & 0xaf) | (dil << 4) | 0x40`.
  `dil` is `1` exactly when `(r12 & 0x18000000000000) == 0`, and `test dil,dil;
  jne 0x51fbbae` is the *only* transition to the consumer. Bit `0x10` is therefore
  set by the title on every path that reaches `IMG+0x3441f0`; our XG code neither
  sets nor clears it. The QWEN candidate "`0x3441f0` is false because our method
  failed to set `[rcx+0xc] & 0x10`" is **REFUTED** by this measurement.

A DR0/DR2 trace was **not** used: it arming all threads previously perturbed
timing into `IMG+0xf2cc4b` (P-0047, P-0048), and the host became unstable during
this session. Static disassembly plus the cold-block branch condition settles the
provenance without touching debug registers.

## 4. What actually makes the consumer return false (MEASURED + static branch)

`IMG+0x344283` calls slot 10; `IMG+0x344298` reads `NumStandardMips` from
`XG_PACKED_MIP_DESC.standard`, then:

```
3442ad  adc esi, eax          ; esi = standard + (standard > standard+packed)
3442af  cmp esi, 7
3442b2  setb sil
3442b6  jae 344382            ; al = 0 -> 0x51fbbb5 je -> int3 at 0x51fbd71
```

The last `GetResourceTiling` of run 12008 is immediately followed by the int3:

```
XG computer tiling dim=3 w=256 h=256 d=32 mips=9 fmt=83 ... tiles=10 standard=9 packed=0 ...
VEH ... at=IMG+0x51fbd71 ...
```

`standard=9` violates the title's `< 7` gate, so `IMG+0x3441f0` returns false.
This is a **contract defect in our `XG_PACKED_MIP_DESC`**: we put the total mip
count into `NumStandardMips` and leave `NumPackedMips = 0`, while `xg_xs.h`
defines those as the split between standard mips and the packed mip tail. The
other 30 tiling calls use `mips=1` and do not reach this gate.

Causality is still **HYPOTHESIS** until the P-0051 intervention moves
`0x51fbd71` from 6 to 0 in production, 5/5. No fix or skip-assert in this step.

## 5. Verdict

* (a) slots called: 1, 2, 8, 10 — MEASURED.
* (b) breaking return: slot 10 `XG_PACKED_MIP_DESC.NumStandardMips = 9` with
  `NumPackedMips = 0` on the last call — MEASURED (log + static gate).
* (c) bit `0x10` at `rcx+0xc`: title-written, guaranteed set on this path —
  MEASURED (static disassembly); QWEN candidate refuted.
* UINT64 return-type defect: real but not causal here — MEASURED (no calls) +
  REPORTED (`xg_xs.h`). Fix unconditionally in P-0051.
