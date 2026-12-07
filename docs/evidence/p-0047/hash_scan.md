# P-0047 — hash-table scan `IMG+0x51fbd71` and its tiling linkage

Image opened read-only. All addresses are RVAs unless prefixed `IMG+`. The wall hypothesis from
`QWEN_OUTPUT13.md` is tested here without a fix.

## 1. Disassembly (MEASURED, `tools/disasm.py`, `.pdata` bounds)

Function: `IMG+0x51fb680 .. IMG+0x51fbd7e`. The int3 itself is an **isolated trap**:
`xref` finds 0 direct branches to `IMG+0x51fbd71`; it is unreachable fall-through bytes after
`0x51fbd6c jmp IMG+0x51fbb7c`. It is entered by an indirect/branch path that jumps to the trap
address, not by ordinary control flow in the decoded function. The decisive gate is:

    051fbba9  lea     rdx, [rsp + 0x50]
    051fbbae  call    0x1403441f0          ; texture-layout consumer
    051fbbb3  test    al, al
    051fbbb5  je      0x1451fbd71          ; int3 when the builder returns false

`IMG+0x3441f0 .. IMG+0x3443a2` is the consumer already measured in P-0044/P-0045: it calls
`XGCreateTextureComputer` (`IMG+0x344235`) and slot 10 `GetResourceTiling` (`IMG+0x344283`),
then reads `NumStandardMips/NumPackedMips`, the 12-byte tilings, and returns `al` = success flag.
False paths include `NumStandardMips == 0` and an initial descriptor flag test. So the int3 is
**not a failed hash lookup**: it is `if (!BuildTextureLayout(...)) int3()`.

## 2. What the table is and who writes it (MEASURED)

Globals read from the image by the scan:

| RVA | meaning at runtime |
|---|---|
| `IMG+0x92a7f38` | bucket count (snapshot: 256) |
| `IMG+0x92a7f40` | pointer to the table base (snapshot: `0x192c8b15310`) |
| `IMG+0x92a7f30` | monotonically increasing value stored in each entry |

Lookup/insertion in the same function:

    051fbad3  lea     r9d, [rdx - 1]        ; mask = count - 1
    051fbae1  and     r8d, edi              ; hash & mask
    051fbae7  shl     rcx, 4                ; 16-byte entries
    051fbae4  mov     rcx, r8
    051fbaeb  mov     r10, qword ptr [rax + rcx]
    ... open addressing with stride 1, masked by count-1 ...
    051fbb47  mov     qword ptr [rcx], r15             ; hash in +0
    051fbb82  mov     dword ptr [rax + rcx + 8], esi   ; counter value in +8

The producer of entries is therefore `IMG+0x51fb680` itself (an interner keyed by the caller's
`(rcx, rdx)` pair from `IMG+0x3bdd7a5/-7a9`). `IMG+0x27578f3` is an upper caller that builds
resource entries; it is not the hash-table writer. The table is 16 bytes/entry, 256 buckets,
qword hash at +0 and a sequence id at +8.

Runtime snapshot at the int3 (line 128023+ in `rtc-typed-6332.log`) confirms the layout:
`base=0x192c8b15310 count=256`; slot 0 `a=0x283e13cfa8bfa31c b=0x16`, slot 9
`a=0x31a8276e654bda86 b=0x19200000061`, empty slots have `a=0`.

## 3. Tiling → wall linkage (MEASURED / temporal)

With `RTC_DIAG_HASH_TRACE=1` and base/count configured but no DR arming, the run reached the
expected wall (`UEF at=IMG+0x51fbd71`). 31 `GetResourceTiling` calls were logged; the last two
successful calls immediately before the trap are exactly the two known bad formats:

    127940: ... fmt=65 ... shape=128x128x1 tiles=32 ... grade=HYPOTHESIS
    127960: ... fmt=65 ... shape=128x128x1 tiles=16 ... grade=HYPOTHESIS
    128022: HASH stats ...
    128023: HASH snapshot tag=int3 ...
    128083: UEF reached ... at=IMG+0x51fbd71

Format 65 is `A8_UNORM` = 1 byte/texel (**REPORTED** from the trusted local larp format table;
larp itself is GPL and was read as data only). Our `format_info` currently assumes 4 bytes and
an arbitrary 128-block tile width, so those two calls produce a wrong tile count and aspect.

A DR0/DR2 attempt with `RTC_DIAG_HASH_ENTRY=0x51fb680` armed 89 threads but logged 0 entries
and died earlier at `IMG+0xf2cc4b`: the DR trace is timing-sensitive and did not reach the hash
wall. That is recorded honestly; the verdict below rests on static disassembly plus the snapshot
run, not on the DR attempt.

## 4. Verdict

**H-A (tiling is on the causal path), with a refinement:** the int3 is not a null hash lookup.
The hash table is an interner written by `IMG+0x51fb680`; the failing branch is the false return
of `IMG+0x3441f0`, which consumes `GetResourceTiling` outputs. The two format-65 HYPOTHESIS
calls are the last tiling calls before the trap. Per the task, the next step is an exact-tiling
fix behind a separate flag and a 5/5 production test; only that intervention can upgrade the
causal reading from MEASURED correlation to MEASURED cause.
