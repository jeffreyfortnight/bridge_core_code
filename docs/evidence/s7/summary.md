# S7 — objwrap_tramp.asm: expanded stubs -> MASM FOR loops

MEASURED 2026-12-10. C++-track only; the Rust oracle is untouched.

- Old source: `git show HEAD:proxy/objwrap_tramp.asm` (10262 lines, 253896 bytes;
  9 x 160 hand-expanded stubs plus 9 data tables).
- New source: `proxy/objwrap_tramp.asm` (275 lines, 7803 bytes; `STUB_ONE` +
  `STUBRANGE`/`STUBTBLRANGE` emit the same 1440 stubs and 9 x 160 DQ entries).
  `git diff --numstat`: 110 insertions / 10097 deletions.

## Equivalence proof (both assembled with the same ml64 flags)

Commands (artifacts are local under `build/s7-evidence/`, not committed):

```
ml64.exe -c -Fo old.obj objwrap_old.asm
ml64.exe -c -Fo new.obj objwrap_new.asm
dumpbin.exe /symbols old.obj > old.symbols.txt   # and new
dumpbin.exe /disasm  old.obj > old.disasm.txt    # and new
dumpbin.exe /RAWDATA old.obj > old.rawdata.txt   # and new
```

MASM version 14.44.35228.0 (VS 2022 BuildTools MSVC 14.44.35207). After
normalising the `Dump of file ...` header line, the dumps are byte-identical:

| dump | normalized SHA-256 | result |
|---|---|---|
| `/symbols` | `adec9d9b992d339708db67fa88797ce7` | IDENTICAL |
| `/disasm` (encoded bytes + mnemonics) | `db7a66b19afa591b0b1c2ba3ae60881b` | IDENTICAL |
| `/RAWDATA` (excluding the embedded debug object path `old.obj`/`new.obj`) | `96789be732482ffc1d0248be21df0c05` | IDENTICAL |

The only textual differences in the raw dumps are the dump header and the COFF
debug-path string naming the temporary object file; neither is code or data.

## Why the first draft failed

`REPT` with a symbol counter (`ns = ns + 1`, `stub_..._&ns`) does not assemble:
ml64 reports `A2008 syntax error : &`. A `FOR n, <...>` loop with a nested
macro invocation does assemble, but a 100/160-item text list exceeds the MASM
text-literal limit (`A2041`), so the slots are emitted as ten 16-item ranges.
The committed file is the version that assembled cleanly and passed the dump
comparison above.

Gate verdict is in `docs/evidence/gate/verify.log` (cpp build + ctest/refdiff).
