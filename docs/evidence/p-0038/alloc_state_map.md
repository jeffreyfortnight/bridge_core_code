# P-0038 §1.2 — what the "descriptor slot allocator" actually is (annotated asm + field map)

Source: `python tools/disasm.py <image> <rva> --count N` (capstone, offline, image opened read-only).
Function bounds come from `.pdata`, not from a guess. All RVAs are image-relative.

## The premise this map replaces

The task assumed `IMG+0x320090` is the allocator (pack + slot issue) and `IMG+0x6ebaa0` its wrapper,
and that the wall is the allocator answering `-1`. Reading the code and the log says otherwise:

| assumption | measurement |
|---|---|
| `0x320090` issues slots | it is a **leaf descriptor packer**: it writes 0x18 bytes at `[rcx]` from its arguments and returns. No global, no allocation, no failure path. |
| the wall is `-1` from an allocator | `0xffffffff00000000` is a **constant the title builds** (`movabs`, 449 sites in `.text`); it is the console "unbound descriptor" encoding, not a return value. |
| the int3 is an unreachable trap after a `jmp` | the int3 is a `je` target: `test rcx,rcx; je trap` at `IMG+0x6eb753`. It fires when the **first argument is NULL**. |

## Function 1 — `IMG+0x6eb740` (`.pdata` 0x6eb740..0x6eb8b0): descriptor-range builder

```
6eb750  test rcx,rcx
6eb753  je   0x6eb888        <-- THE WALL: rcx == 0 -> int3
6eb759  test byte [rbx+0x10], 4
6eb75f  mov  rax,[rbx+0x30]   ; optional linked list walk (skips entries whose low bits == 2)
6eb790  lea  rdi,[rsp+0x28]
6eb798  call 0x6eb8b0         ; allocates/loads the 0x18-byte descriptor record
6eb7a0  mov  [rdi+8], rbx     ; owner
6eb7a4  mov  byte [rdi+0x10], 0x14
6eb7a8  mov  dword [rdi+0x12], -1
6eb7af  mov  word  [rdi+0x16], 0xffff
6eb7b5  mov  ecx,[rsi+8]      ; count
6eb7c0  movzx ecx, word [rbx+0xc] & 0xfff   ; stride (32 for CBV_SRV_UAV)
6eb7dd  imul edx, ecx         ; index*stride
6eb7e4  cmp  edx, eax         ; vs count*stride
6eb7e6  jae  0x6eb88e         ; out of range -> the "overflow" branch
6eb819  call 0x6eb900         ; fill the 8-byte CPU handle
```

Field map of the record it builds at `[rdi]`:

| offset | size | meaning (measured use) |
|---|---|---|
| +0x00 | 8 | descriptor pointer (written by `0x6eb8b0`) |
| +0x08 | 8 | owning range object (`rbx`, the heap/range it belongs to) |
| +0x10 | 1 | descriptor type: `0x14` = CBV_SRV_UAV (the same value `0x2474700` maps to a 32-byte stride) |
| +0x12 | 4 | index; `-1` while unbound, filled by `0x6eb900` |
| +0x16 | 2 | `0xffff` while unbound |

There is **no head/cursor/limit field anywhere in this function**: it is not a free-list allocator.
The "no slot" idea has no data structure to live in on this path.

## Function 2 — `IMG+0x6ebaa0` (0x6ebaa0..0x6ebbe2): the create wrapper

```
6ebae7  call 0x4faf600        ; optional pre-step (rcx != 0)
6ebaf7  call 0x52a40a0        ; builds the 0x60-byte descriptor object (vtable IMG+0x61e0360)
6ebafc  mov  rsi,[rsp+0x50]
6ebb25  call 0x320090         ; pack the console descriptor into [rsi+8..0x18]
6ebb30  call 0x4ec54f0        ; -> jmp 0x6dc20: the actual create, returns bool in AL
6ebb35  test al,al
6ebb37  je   0x6ebbb4         ; FAILURE: release the object and return 0
6ebb44  movabs rax,0xffffffff00000000   ; the "unbound" descriptor payload
6ebb5e  mov  rax,[rsi+0x28]
6ebb62  mov  [rax+8],rsi ; [rax+0x10]=0x14 ; [rax+0x12]=-1 ; [rax+0x16]=0xffff
6ebbad  call 0x4ec5bb0        ; create the view (device slot through the descriptor object)
6ebbbe  mov  rax,rsi          ; success: the descriptor object
```

So `0x6ebaa0` **returns 0 exactly when `0x6dc20` returns false**. That NULL is what the caller then
hands to `0x6eb740`, which is why the int3 fires. The wall is a *failed create*, not an allocator.

## Function 3 — `IMG+0x6dc20` (0x6dc20..0x6de5e): the create itself

```
6dc2f  movzx eax, word [rcx+0xc] & 0xfff ; stride
6dc42  imul  eax, dword [rcx+8]          ; size = count*stride
6dcc2  mov   rdi,[rbx+0x10]              ; the resource pointer (arg2)
6dce2  call  0x2474690                   ; generic allocate(size, align) -> 0 = failure
6dcea  je    0x6de1f                     ; allocation failed -> return false
6dd17  call  0x455ac2b0                  ; range/copyability check -> false -> 0x6dd51
6dd85  call  qword [rax+0x428]           ; DEVICE TABLE SLOT 0x85 (133)
6dd94  test  ebx,ebx ; js 0x6de0b       ; HRESULT < 0 -> release, return false
```

`0x2474690` is a thin allocator shim: `if (r8 == 0) return 0; if (cl & 1) round up to 0x80;
jmp 0x221ad20`. Its failure returns 0, which is the *only* "no memory" path in this function — and it
is a plain allocation failure, not a slot index.

`0x2474700` (right after it) is the descriptor-size helper: type `0x14` -> 32 bytes when `dl == 1`,
8 otherwise; type `0x76` -> 8/16; anything else jumps to `0x4d9f3c0` (an unknown-type failure).

## Function 4 — the caller that turns NULL into the assert

`IMG+0x5b04073..0x5b04092` (`.pdata` 0x5b03cb0..0x5b041a4):

```
5b04073  call 0x6ebaa0                 ; rax = descriptor object
5b04078  mov  r8,[IMG+0x8406318]
5b0407f  mov  rcx,rax                  ; <-- the range argument for 0x6eb740
5b04085  mov  [rsi],r14                ; r14 = 0xffffffff00000000 (the unbound payload)
5b04088  mov  [IMG+0x84062f8],rax      ; the NULL is also stored in a global
5b0408f  mov  [rsi+8],ebx
5b04092  call 0x6eb740                 ; rcx == 0 -> int3 at 0x6eb888
```

There is **no NULL check** between the create and the assert: one failed create is enough.
`IMG+0x1edbfd8..0x1edc007` is a second, structurally identical site (result stored in
`IMG+0x8d59bd8`), which is why the wall fires more than once per run.

## Why this matters for the instrument

A DR watchpoint on a "free-list head" has nothing to watch: no such field exists. What the DR trace
*can* measure is how often the create path runs, what it is handed, and what it returns — that is how
`RTC_DIAG_DESCALLOC` is wired (entry RVA from config, not from this file).
