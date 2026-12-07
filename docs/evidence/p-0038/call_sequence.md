# P-0038 §1.6 — ordered calls between the descriptor-heap creation and the first `IMG+0x6eb888`

Source: `%TEMP%/rtc-typed-16272.log` (standard stack, 2026-12-07, `docs/evidence/p-0038/run1.launcher.log`).
The log interleaves seven proxy DLLs, so the sequence below keeps only the descriptor/resource lines
and the throws that belong to the same thread (`tid=21564`).

    line 2510   DESCHEAP create type=0 count=1245184 flags=0x1 node=1 placement_addr=0x2635e930000
                placement_size=0x2600000 expect=0x2600000 placed=true hr=0x0        <- the title's own memory
    ...
    #36         slot=0x85 OpenExistingHeapFromAddress hr=0x0  -> CreatePlacedResource hr=0x0
    #36         slot=0x12 CreateShaderResourceView   (rcx_is_wrapper=true)
    #36         slot=0x13 CreateUnorderedAccessView
    #37         slot=0x85 va=0x2620c013000  region_size=0x70a5d000  off=0x18ca3000
    #37         no section for va -> OpenExistingHeapFromAddress hr=0x0
    #37         REAL CreatePlacedResource hr=0x0 res=0x26536aa71e0
    #37         slot=0x13 CreateUnorderedAccessView
    #38         slot=0x85 va=0x261f3371c20  region_size=0x896ff000  off=0x1c20
    #38         desc words=[1,0,0,0,8000,0,1,10001,0,1,0,1,20004,0]   (a 32 KiB buffer, same as #37)
    #38         no section for va=0x261f3371c20 (found=0) -> falling back to the address heap
                ... D3D12Core throws com_error with obj_plus8=0x8007000e (E_OUTOFMEMORY) ...
    #38         OpenExistingHeapFromAddress hr=0x8007000e heap=0x0
    line 145324 VEH code=0x80000003 at=IMG+0x6eb888   rcx=0x0
                bt: IMG+0x6eb888 <- IMG+0x5b04097 <- IMG+0x1eba80b <- ...

## What the sequence says

1. Every placement opens a heap over the **whole** `VirtualQuery` region, and that region grows as the
   title commits more of its pool: `0x70a6f000` (#27) -> `0x70a5d000` (#37) -> `0x896ff000` (#38).
   Because the size changes, each call produces a **distinct multi-GB heap** (D3D12Core only reuses a
   heap for an identical address+size, which is why some heap pointers repeat).
2. Call #38 is the first one whose region no longer fits the PC heap budget: `E_OUTOFMEMORY` from
   `OpenExistingHeapFromAddress`, which is the *only* failure our handler can return here (the
   section path had no section for this VA: `found=0`).
3. That HRESULT makes `0x6dc20` return false -> `0x6ebaa0` returns 0 -> the caller at `0x5b04092`
   passes NULL to `0x6eb740` -> `test rcx,rcx; je` -> int3. There is no NULL check in between.
4. The same thread later uses the stored NULL, which is where the `0xffffffff00000001` execute fault
   comes from (P-0034's "garbage indirect call").

## Control experiment (P-0038, `standalone`)

`tools/scratch/addr_heap_probe.rs` (no game, own device) MEASURED:

| shape | `OpenExistingHeapFromAddress` |
|---|---|
| `VirtualAlloc(RESERVE|COMMIT)` 32 KiB .. 2305 MiB, address = allocation base | `hr=0x0` |
| same, address = base+0x1c20 (not 64 KiB aligned) | `hr=0x80070057` E_INVALIDARG |
| `VirtualAlloc(RESERVE)` 3 GiB with only 2.3 GiB committed, address = base | `hr=0x80070057` |
| a 2.3 GiB heap while a 1.75 GiB heap is alive (fresh process) | `hr=0x0` |

So the runtime accepts the shape the title produces; it is the **accumulation** of one multi-GB heap
per placement inside a single process that runs the budget out. That is what P-0039 addresses.
