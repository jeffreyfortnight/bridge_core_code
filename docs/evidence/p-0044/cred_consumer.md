# P-0044 — verdict: the fatal slot-10 call is `XGCreateTextureComputer`, not a credential blob

Spec: `QWEN_OUTPUT12.md` §1. Image opened read-only; no image patch, no network.
Truth labels follow `AGENTS.md`.

## 1. CRED trace (MEASURED, `RTC_DIAG_CRED_TRACE=1`, pid 18464)

`cred_x` (`xcrdapi.dll`) has exactly one export in `proxy/exports/cred_x.txt`:
`DStorageGetFactory`. The new diagnostic line from the production stack:

    CRED call export=DStorageGetFactory ordinal=0 rcx=0x7ff6948ec7d8
         rdx=0x7ff695ee5e78 r8=0x0 r9=0x0 ret=0x00000000
         out=0x7fffafc27678 class=OUR_OBJECT caller=IMG+0x1d8e4f5

`class=OUR_OBJECT` means the returned pointer's first word equals one of our static
vtables (`typed_cred.rs::VTBL`, `FILE_VTBL`, `STATUS_VTBL`, `QUEUE_VTBL`). No
`ASN1_SEQUENCE(cert?)`, `VTBL_LIKE` or unclassified pointer is returned by this
export. The title then opens all RPF files and creates queue/status/file objects
through that factory (typed log lines 29–40, 4077+); all are our objects.

At the fatal fault:

    VEH regs ... rcx=0x2853960b4b0 ... [rsp]=IMG+0x344287
    FAULTCTX MEM reg=rcx base=0x2853960b4b0
      bytes=209dafb1ff7f0000 3ab10d1900060088 ...
    FAULTCTX HIT where=r10 off=+0x50 base=0x7fffb1af9d20

That `rcx` is **not** any credential object. It is created two lines before the
fault by another module:

    CALL XGCreateTextureComputer state=0xafa42fde28 out=0xafa42fde00 desc=0x0 mode=linear
    XGCreateTextureComputer -> obj=0x2853960b4b0 vtbl=0x7fffb1af9d20
    VEH code=0xc0000005 at=0xffffffff00000001 ... rcx=0x2853960b4b0

The first qword of `rcx` is `0x7fffb1af9d20`, exactly our `xg_xs.dll` vtable.
The DER/X.509-looking bytes are **past the end** of `Computer`: our struct is
`#[repr(C)] struct Computer { vtbl: *const usize }`, i.e. 8 bytes. They are
adjacent heap data, not a certificate returned by a credential export.
The credential type-confusion hypothesis in the task is REFUTED (MEASURED).

## 2. Consumer disassembly (MEASURED, `tools/disasm.py`, image read-only)

Function bounds from `.pdata`: `IMG+0x3441f0 .. IMG+0x3443a2`.

    0034422f  lea     r15, [rsp + 0x40]          ; out parameter
    00344232  mov     rdx, r15
    00344235  call    0x145f3ff40                ; IAT thunk IMG+0x5f3ff40
    0034423a  mov     rcx, qword ptr [r15]       ; rcx = the returned object
    ...
    0034426f  mov     r10, qword ptr [rcx]       ; r10 = object's function table
    00344272  mov     qword ptr [rsp + 0x30], r8 ; stack arg 3 = tiling output array
    00344277  mov     r8, r14                    ; arg 3 = packed mip desc buffer
    0034427a  mov     dword ptr [rsp + 0x28], esi; stack arg 2 = first subresource = 0
    0034427e  mov     qword ptr [rsp + 0x20], rax; stack arg 1 = &count (0x10)
    00344283  call    qword ptr [r10 + 0x50]     ; slot 10 -> 0xffffffff00000001

The IAT thunk at `IMG+0x5f3ff40` is `xg_xs.dll!XGCreateTextureComputer`
(MEASURED by parsing the PE import directory: `ft=0x6793f40`, name at hint+2).
`[rsp]=IMG+0x344287` is the return address of this exact call.
The caller passes 7 arguments (4 in registers, 3 on the stack) and then reads
the filled count and 12-byte records — the shape of `GetResourceTiling`.

## 3. Contract (REPORTED from trusted local GDKX, locked by a unit test)

Trusted local archive `C:\unreal_project\GDKX\...9661.zip`, inner
`2026.10-GDKX-ExtractedforBuildSystems.ZIP`, header
`Microsoft GDK/261000/xbox/include/gen9/xg_xs.h`, vendored verbatim to
`gdkx/Microsoft GDK__261000__xbox__include__gen9__xg_xs.h`.

`class XGTextureAddressComputer` declares 14 virtual methods, in order:

| slot | byte offset | method |
|---|---|---|
| 0 | 0x00 | AddRef |
| 1 | 0x08 | Release |
| 2 | 0x10 | GetResourceLayout |
| 3 | 0x18 | GetResourceSizeBytes |
| 4 | 0x20 | GetResourceBaseAlignmentBytes |
| 5 | 0x28 | GetMipLevelOffsetBytes |
| 6 | 0x30 | GetTexelElementOffsetBytes |
| 7 | 0x38 | GetTexelCoordinate |
| 8 | 0x40 | CopyIntoSubresource |
| 9 | 0x48 | CopyFromSubresource |
| **10** | **0x50** | **GetResourceTiling** |
| 11 | 0x58 | GetTextureViewDescriptor |
| 12 | 0x60 | IsTiledResource |
| 13 | 0x68 | GetSwizzlePatternInfo |

Slot 10 signature from the header:

    HRESULT GetResourceTiling(
        UINT32* pNumTilesForEntireResource,
        XG_PACKED_MIP_DESC* pPackedMipDesc,
        XG_TILE_SHAPE* pStandardTileShapeForNonPackedMips,
        UINT32* pNumSubresourceTilings,           // in: capacity; out: count
        UINT32 FirstSubresourceTilingToGet,
        XG_SUBRESOURCE_TILING* pSubresourceTilingsForNonPackedMips);

`XG_SUBRESOURCE_TILING` = `UINT32 WidthInTiles; UINT16 HeightInTiles;
UINT16 DepthInTiles; UINT32 StartTileIndexInOverallResource;` (12 bytes) —
matches the 12-byte records the title reads after the call.
A new unit test locks `slot 10 * sizeof(usize) == 0x50` and `slots == 14`.

## 4. Where our layer breaks the contract (MEASURED, code + fault)

`proxy/crates/rtc-proxy/src/typed_gfx_extra.rs` builds a table of **9** slots:
`0=qi`, `1=release`, `8=copy_linear`, `2..7=notimpl` (and it uses `QueryInterface`
where the header says `AddRef`). Slot 10 does not exist. Reading `[r10+0x50]`
therefore reads past the end of our table and gets the sentinel
`0xffffffff00000001` — the observed execute(DEP) target. No credential export
is involved in producing that pointer.

PRECEDENT (larp @84241f6, GPL, read-only, no code/names copied):
`crates/larp-hle/src/modules/xg.rs` documents a 13-slot table with
`0x50 = tiling`, signature `(tiles, packed, shape, in/out count, first, out)`
and writes every out-parameter before returning `S_OK`. This agrees with the
local GDKX header and with the measured call site; it is not copied into our code.

## 5. Verdict

1. Producer of the object in `rcx`: `xg_xs.dll!XGCreateTextureComputer` (our
   `typed_gfx_extra.rs`), called from `IMG+0x344235`, not `xcrdapi.dll`.
2. Contract: `XGTextureAddressComputer`, 14 virtual slots; the object must own
   its descriptor/layout state, not just a vtbl pointer.
3. Slot 10 (`+0x50`) semantics: `GetResourceTiling`; all out-parameters must be
   written honestly, `pNumSubresourceTilings` is capacity-in/count-out.
4. Our defect: a 9-slot, mostly-`notimpl` table handed to a title that calls
   slot 10 → out-of-bounds function pointer → fatal execute fault.

Per `QWEN_OUTPUT12.md` §2, the fix must implement this measured contract; a
credential object wrapper would fix nothing and is NOT to be built.
