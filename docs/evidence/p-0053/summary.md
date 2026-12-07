# P-0053 — static naming of `IMG+0x344196` / `IMG+0x56b69`, slots 8/9 audit

NO GAME LAUNCH in this step. Image opened read-only with `tools/disasm.py`; all outputs below are
saved next to this file. Truth labels are kept separate: disassembly is MEASURED static, causal
claims that need a run are HYPOTHESIS.

## 1. `IMG+0x344196` — MEASURED static

Function bounds `IMG+0x343e80..0x3441e9` (`.pdata`). The trap is a one-instruction assert:

```
344145  vmovups xmm0,[rbx]          ; 16-byte allocation-info record
344149  vmovups [rsi],xmm0          ; -> caller's out
34414d  cmp qword ptr [rsi+8],0x1000; alignment must be 0x1000
344190  cmp dword  ptr [rsi+4],0    ; HIGH DWORD of SizeInBytes must be 0
344194  je  344197                  ; ok
344196  int3                        ; size does not fit 32 bits
```

The 16-byte record comes from a call `qword ptr [rax+0xc8]` on the global device object at
`IMG+0x8759d00`, with `rcx=&stack+0x38`, `r8=1`, `r9=1`, and our descriptor on the stack.
`devwrap.rs` `NAMES[25] = "GetResourceAllocationInfo"`, so `+0xc8` is device slot 25; its
PC return is `D3D12_RESOURCE_ALLOCATION_INFO { SizeInBytes, Alignment }`, which matches the
two checks at `+8` and `+4`.

Caller chain (MEASURED): `IMG+0x51fbdb5` (function `0x51fbd80..0x51fbdcf`) calls `0x343e80`,
then copies `dword [rsp+0x20]` and `dword [rsp+0x28]` into two title out pointers.
Therefore the assertion is **not** a check of XG slot 2/8/10 return data or texture bytes;
it is a 32-bit overflow assert on `GetResourceAllocationInfo.SizeInBytes`.

**HYPOTHESIS to confirm in one bounded run:** our `get_resource_allocation_info_x` writes
`alloc_info::FAILED = { size: u64::MAX, alignment: 0 }` when `for_descs` fails; high dword
`0xffffffff` would fire this int3. It is a code reading, not yet a measured cause. Enable
`RTC_SLOT25_TRACE=1` during the bounded confirmation and look for `size=0xffff...`.

## 2. `IMG+0x56b69` — MEASURED static, producer UNKNOWN

Function bounds `IMG+0x56a20..0x56b95`. It appends a 16-byte record to a list builder `r14`:

```
56b13  mov  rax,[r14+0x18]          ; cursor
56b17  cmp  rax,[r14+0x28]          ; end
56b1b  jb   56b42
...
56b69  mov  dword [rax],   ecx      ; AV when rax == 0xffffffffffffffff
56b6b  mov  dword [rax+4], ebx
...
56b78  mov  [r14+0x18], rax         ; cursor advanced
```

`r14 = [r15+0x127c8]`, where `r15` is the large stack context passed by the caller at
`IMG+0x1236cd` (`call 0x56a20`). `0x56a20` has 352 direct callers, so the producer of the
cursor is not unique statically. The initializer at `IMG+0x188430` creates the list object,
but does not write `+0x18 = -1`.

**HYPOTHESIS:** the `-1` cursor was stored earlier from a proxy return that used `-1` /
`u64::MAX` as a failure value (candidate: `alloc_info::FAILED.size`), or it is a stale
uninitialized field in the title's stack context. Runtime VEH from the earlier full+mixed
run showed `r14` inside the thread stack and `rax=0xffffffffffffffff`; that is consistent
with a stale stack field but does not name the writer. One cold DR at `0x56b69` or a traced
suspect export would settle it. Do not patch or skip.

## 3. Slots 8/9 contract audit — MEASURED static + previous runtime log

`xg_xs.h` declares:

```
slot 8 CopyIntoSubresource(this, pTiledResourceBaseAddress, Plane, Subresource,
                            pLinearData, RowPitchBytes, SlicePitchBytes)
slot 9 CopyFromSubresource(this, pLinearData, Plane, Subresource, Sample,
                            pTiledResourceBaseAddress, RowPitchBytes, SlicePitchBytes)
```

Our `copy_linear(this, dst, x, y, src, row_bytes, total_bytes)` uses the same register
shape for slot 8 but **the wrong meaning**: `x=Plane`, `y=Subresource`, `row=RowPitch`,
`total=SlicePitch`; it computes `copy_plan(total,row)` and performs a linear memcpy from
`src` to `dst`. It ignores Plane/Subresource when choosing the destination offset and does
no tile/detile. The measured P-0050 log confirms the title's register values
(`x=0 y=1..6 row=0x100 total=0x2400`, etc.), i.e. header arguments. Slot 9 has 7 args
after `this`; our 6-arg handler is an **ABI mismatch** as well (not called in the trace).

This is a confirmed header-vs-code defect (REPORTED header, MEASURED code reading). It is
NOT yet shown to cause `0x344196`: that trap is the allocation-size assert above. Any
copy fix must stay gated and must not be claimed as closing this endpoint without a run.

## 4. Format 65 / thin_block in `full` — MEASURED static + unit tests

`full_layout` and `tiling_plan(d)` with `full` call `tiling_plan_inner(d, true, true)`;
`format_info_exact(65) = (1,1,1,"DERIVED")` and `thin_block(16,1,1) = [256,256,1]`.
The unit test `full_layout_uses_factual_bytes_and_header_offsets` passes (2048x2048 A8 =
4 MiB, 1 byte/element). So format 65 and the aspect are **fixed in `full` by construction**;
the baseline `tiling` table keeps the old guessed values for A/B.

## 5. Verdict

* `0x344196`: MEASURED static — 32-bit overflow assert on device slot 25
  `GetResourceAllocationInfo.SizeInBytes`; `FAILED.size = u64::MAX` is the candidate producer
  (HYPOTHESIS until traced).
* `0x56b69`: MEASURED static — write through a list cursor that is `-1`; writer UNKNOWN,
  stale-stack/failure-return candidates HYPOTHESIS.
* Slots 8/9: MEASURED contract defect; not proven causal for either endpoint.
* No run, no image patch, no skip-assert in this step.
