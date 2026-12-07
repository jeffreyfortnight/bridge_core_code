# P-0056 — who writes the cursor at `IMG+0x56b69`

No launch was made for this step. Static bytes come from `docs/evidence/p-0053/` (capstone,
image opened read-only) plus the title's own copy of the faulting instruction, which the P-0055
run logged byte-for-byte (`VEH code_bytes` / `FAULTCTX INSN`). Runtime numbers come from the P-0055
log `%TEMP%/rtc-typed-2652.log` (pid 2652, fix stack, 163 140 lines), which is still on disk.
Labels: MEASURED = a command ran here and its output is named; REPORTED = read in a document;
HYPOTHESIS = says what would settle it.

## Verdict first

**The premise "the field `+0x18` held `-1` and something wrote it" is REFUTED (MEASURED).**

`IMG+0x56b69` is not a cursor load and not a sentinel check. It is the *store* at the end of the
title's 16-byte record append, and the address it writes is taken from `[r14+0x18]`. In pid 2652
that field held `0x52544f424a570000`, which is our own `ObjWrap` magic (`MAGIC_BASE | Kind::List`,
`objwrap.rs`), not `-1`. The `-1` in the VEH record is the kernel's report of a **non-canonical**
access: `#GP` does not update `CR2`, so Windows fills `ExceptionInformation[1]` with stale `CR2`
and `ExceptionInformation[0]` defaults to read. That is why a write instruction appears in the log
as "AV read at `0xffffffffffffffff`".

So there is no writer to name, no `mov -1` to find, and no "sentinel 0" fix to make. What the code
does have is a **type mismatch**: the object the title appends commands to is our thin PC vtable
shim, and the title treats it as its own command-stream header.

## 1. Faulting instruction — MEASURED static + MEASURED runtime

Static (`static_56b69.txt`, function bounds `IMG+0x56a20..0x56b94`):

```
56b13  mov  rax,[r14+0x18]      ; write cursor
56b17  cmp  rax,[r14+0x28]      ; end of the block
56b1b  jb   56b42               ; room → append
56b1d  mov  rax,[r14]           ; otherwise: grow through vtable slot
56b2b  mov  rax,[rax+0x70]
...                             ; epilogue, then jmp rax  (tail call, rcx=r14, edx/r8d/r9d = args)
56b42  mov  dl,[r14+0x143]
56b49  or   dl,[r14+0x140]
56b50  mov  ecx,0x4002c400
56b55  jne  56b69               ; flags non-zero → use 0x4002c400
56b57  movzx ecx,[r14+0x141]
56b5f  and  ecx,1
56b62  lea  ecx,[rcx*4+0x4002e800]
56b69  mov  [rax],ecx           ; <-- AV here
56b6b  mov  [rax+4],ebx
56b6e  mov  [rax+8],edi
56b71  mov  [rax+0xc],esi
56b74  add  rax,0x10
56b78  mov  [r14+0x18],rax      ; cursor advanced
56b7c  mov  byte [r14+0x140],0
```

Runtime: the log's `FAULTCTX INSN base=IMG+0x56b68` dump starts one byte *inside* the `lea` and
contains `89 08 89 58 04 89 78 08 89 70 0c 48 83 c0 10 49 89 46 18`, i.e. exactly the block above.
`split_at_exception_address=96` → `IMG+0x56b69`. The reported address is therefore the store itself
and `rcx=0x4002c400` in the register dump matches the `mov ecx,0x4002c400` constant, so the
`jne` path was taken.

## 2. What the object at `r14` is — the contract of `+0x18`

Fields the code touches on `r14`, and nothing else:

| offset | use in `IMG+0x56a20..0x56b94` |
|---|---|
| `+0x00` | vtable; grow entry at `[[r14]+0x70]`, called with `rcx=r14` |
| `+0x18` | write cursor (qword), advanced by 16 after every append |
| `+0x28` | end of the writable block (qword) |
| `+0x140` | byte flag, cleared after each append |
| `+0x141` | bit 0 selects the packet header (`0x4002e800` / `0x4002e804`) |
| `+0x143` | byte flag, OR-ed into the same test |

Record written: `{ dword0 = 0x4002c400 | 0x4002e800|bit, dword1 = edx, dword2 = r8d, dword3 = r9d }`
— a 16-byte command packet with an AMD-style type-1 header, not a pointer list.

**Consumer checks (MEASURED static): none.** The only guard is the unsigned `cmp rax,[r14+0x28]`
/ `jb`. There is no `cmp rax,0`, no `cmp rax,-1` anywhere in the function, and `-1` can never pass
`jb` against any end pointer. A `-1` cursor would always take the grow path
(`[[r14]+0x70]`), never reach `56b69`. This alone kills the sprint's model.

**Stores to `+0x18` (MEASURED static):** exactly one, `56b78` (advance by 16). The initialiser
never writes `-1`. A whole-`.text` scan of the image for a `mov [reg+0x18],-1`-style writer is not
usable evidence (disp `0x18` occurs in tens of thousands of unrelated instructions), so the scan was
run on the *container* field instead, see §3.

## 3. Provenance of `r14` — MEASURED static + MEASURED runtime

```
56a30  mov r14,[rcx+0x127c8]        ; ctx field
56a42  test r14,r14
56a45  jne  56a5a                   ; already set → use it
56a47  lea rcx,[r15+0x12780]        ; &container
56a4e  call IMG+0x188430            ; lazy init, stores [container+0x48] = ctx+0x127c8
56a53  mov r14,[r15+0x127c8]
```

The initialiser `IMG+0x188430` (`static_list_init.txt`) writes `mov [rdi+0x48],r14` with
`rdi = ctx+0x12780`, i.e. it *does* write the field — with a value that came out of a title-global
registry lookup (`IMG+0x75e7360`, node read at `[rax]`). It never writes `-1`.

Runtime (pid 2652), MEASURED:

- `VEH regs ... r14` is not printed, but `FAULTCTX MEM reg=r14 base=0x1c8674651e0` dumps 0x100 bytes
  and the same run logs `OBJ LIST wrap=0x1c8674651e0 real=0x1c8ee684de0 vtbl=0x7ffcc4c2b630
  pc_slots=28` (line 195).
- `pc_slots=28` is `HEADER_PC_SLOTS[Kind::List]`, and the only `Kind::List` wrapper creation in the
  proxy is `devwrap.rs` `CreateCommandListX` (`objwrap::wrap_with_iid(Kind::List, ..)`, single call
  site). So `r14` is the handle we returned to the title from `CreateCommandListX`.
- The dump matches `struct ObjWrap { vtbl, real, refs, freed, magic, asked_iid: Guid, aux }`
  byte for byte: `+0x00` fake vtbl, `+0x08` real PC object, `+0x10` `refs=1/freed=0`,
  `+0x18` `0x52544f424a570000`, `+0x20..0x2f` the asked IID, `+0x30` `aux=0`.
- Therefore `+0x28`, read as the "end" pointer, is the *tail of a GUID* (`0x55a4a542aeb3a88b`), and
  `+0x140/+0x141/+0x143` are past the end of the 0x38-byte allocation — the title reads and branches
  on heap bytes it does not own. `jb` was true (`0x5254… < 0x55a4…`) and the flag byte was non-zero,
  so the append ran and wrote to `0x52544f424a570000`.

**Not `-1`, not `0`, not an uninitialised field: our command-list wrapper is the object the title
encodes commands into.**

How the pointer got into `ctx+0x127c8` is now discriminated by the p-0056 run (§6): it is **not** one
of our out-parameters. `CreateCommandListX` stores the handle into a *stack temp* (625 calls, 5
distinct `out` slots, all `0x7f8b7f…`, none inside the crash context), and the only `Kind::List`
writer in the proxy is that call, so our layer never
wrote the pointer into the title's context. The title itself places the handle there (its own `mov`
or struct copy), then encodes into it. That makes the mismatch **structural**: whatever the field is
called, the title expects the object returned by list creation to carry a writable record stream.

Why the title expects that is HYPOTHESIS: GDKX D3D12 command lists are encoded by the title itself
(inline writers in the header), so a 0x38-byte PC vtable shim is not shape-compatible. Settled by
reading `d3d12_xs.h` in `C:\unreal_project\GDKX\2026.10-…ZIP` (6.8 GB nested archive, not read in
this step: UNKNOWN here).

## 4. Event accounting — MEASURED, corrects P-0053..P-0055

`%TEMP%/rtc-typed-2652.log`:

- `VEH code=0xc0000005 at=IMG+0x56b69`: **6 lines**, one per proxy module (chad_x, audio_x, apu_x,
  gfx_extra, alloc_shim, gfx_x), one tid (6616), one key. **One exception, not 10.**
- `FAULTCTX code=` 5 lines, `UEF reached (no frame handler handled it) … at=IMG+0x56b69` 4 lines.
- The `UEF` line proves the exception was **not** handled by any SEH frame: this is the terminal
  crash, even though 6.6 k lines follow it (other threads, while the process is dying).
- The P-0054/P-0055 runner counted the 6 duplicate handler lines as "10 handled AV events per run"
  by substring. `0x56b69` is 1 event per run, and it is fatal. The count 10 is literally
  6 `VEH code=` + 4 `UEF reached` lines that share the substring `at=IMG+0x56b69` (verified in §6).

## 5. Consequences for the fix tree

- P-0057 V1 (`return 0` instead of `-1`) and V4 (`fix the count/flag`) have no object: no `-1` is
  written and no count guards the field.
- The real repair is about **shape**: either the handle we return from `CreateCommandListX` offers a
  writable 16-byte-record stream at `+0x18/+0x28` with a grow entry at `[vtbl+0x70]`, or the title
  must stop receiving our shim for that call. Either way it is a new gated flag, default OFF, and the
  P-0057 gate (`0x56b69` 10→0, sentinel 0, all guards 0, no regression, 0 timeouts, ≥5/5) stays the
  same.
- A shaped buffer discards whatever the title encodes into it, and the records look like GPU
  register writes (`0x4002c400` / `0x4002e800|bit` are type-1 headers). So the experiment must be
  labelled "records captured and dropped" until the packets are either translated or proven to be
  diagnostic-only. Mechanism of the grow path is already known: `[[r14]+0x70](rcx=r14, edx, r8d,
  r9d)` — nothing else in the function touches `+0x18`.
- No image patch and no skip-assert is implied by any of this.

## 6. Bounded run p-0056 (MEASURED, pid 7556, `docs/evidence/p-0056/`)

`tools/scratch/bounded_run.ps1 -Tag p-0056 -XgFull -XgMixed -AllocExact`, free commit 39.29 →
39.15 GiB, duration 26.62 s, no timeout, `slot25=0`, `int3_344196=0`. Wall: `IMG+0x56b69` again.

- `at=IMG+0x56b69` lines: **10**, of which 6 are `VEH code=` (one per proxy module) and 4 are
  `UEF reached`. This is the whole "10 events/run" figure — nothing else contributes.
- Crash context identical to pid 2652: `access=read target=0xffffffffffffffff`, tid 17380,
  `r14` = a `Kind::List` ObjWrap (`OBJ LIST wrap=0x28c4af23bc0 real=0x28cd1c8e090
  vtbl=0x7ffce761b630 pc_slots=28`), dump `[vtbl, real, 0x1, 0x52544f424a570000, iid_lo, iid_hi, 0]`
  — the same magic in `+0x18` and the same GUID tail in `+0x28`.
- Title context `r15 = 0x28b2d3147c0`, so the field is at `0x28b2d326f88 = ctx+0x127c8`.
- All 625 `DEV CreateCommandListX` lines carry `out=`: 5 distinct values, all stack addresses
  (`0x7f8b7ff020..0x7f8b7ff5e0`), **0** inside the context window, **0** equal to `ctx+0x127c8`.
  Our layer therefore never received that field as a list out-parameter; the title stores the handle
  there itself.
- The new `out=` field is the only code change of P-0056: one extra argument in an existing
  diagnostic line, no new flag, no behaviour change, cost-free when the line is not emitted.

## Commands run (MEASURED)

    python tools/scratch/cursor_scan.py <image> 0x127c8        # .text scan, 6 store hits, none -1
    python - <<dump FAULTCTX/VEH lines of %TEMP%/rtc-typed-2652.log>>
    Select-String objwrap.rs / devwrap.rs                      # single Kind::List creation site
    powershell -NoProfile -File tools/verify.ps1               # -> docs/evidence/p-0056/verify.log
    powershell -NoProfile -File tools/scratch/bounded_run.ps1 -Tag p-0056 -XgFull -XgMixed -AllocExact
                                                              # -> launcher.out.txt, rtc-typed-7556.log
