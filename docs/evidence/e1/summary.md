# E1 — static name of the deferred-release verification (MEASURED, image READ ONLY)

Commands (all `tools/disasm.py` / `tools/pe_rva.py`, dumps saved beside this file):
`0x4fb0ddd`, `0x4fb0e24`, `0x4fb0e3a`, `0x4fb0a50`, `0x4fb0a90`, `0x4fb0ad0`,
`0x4fb0b40`, `0x4fb0c80`, `0x10a330`, `0x10a2a0`, `0x2474870`, plus raw windows at
`0x75ddb60` (BSS ring — no file bytes), `0x68929d0` (tagged-object table) and `0x10a330`.

## What the helper actually is

`IMG+0x2474740` pushes `rcx` into the 2-entry ring at `IMG+0x75ddb60` (write index
`0x75ddb78`, read index `0x75ddb74`). When the ring is full it skips entries equal to `-1` and
calls `IMG+0x4fb0a50(object, flag=1)`.

`IMG+0x4fb0a50` **does not pass the ring object itself as the verified object**:
- `tag = object >> 0x38`; the allowed range is tag 0..4 (the `bzhi`-style range check at
  `0x4fb0a5d..0x4fb0a63`),
- `bucket = [IMG+0x68929d0 + tag*8]`; `verified = [bucket + 0x10]`,
- `expected = object & 0x00ff_ffff_ffff_ffff` (low 56 bits, `bzhi rdx, rdx, 0x38` at `0x4fb0aba`),
- calls `IMG+0x4fb0ad0(verified, expected, arg3, flag)`.

`IMG+0x4fb0a90` builds arg3 as a 0x38-byte struct `{0, 0x10a330, 0...}` on the stack. This is
NOT an owner/deleter struct. The helper:
1. `call [vtable(verified) + 0x60]` (slot 12) → `rdi`;
2. `IMG+0x10a2a0` fills a 0x38-byte context (`[0] = 0x41200000` = 10.0f, five fields) — a
   comparison/logging context, not a deleter;
3. `rdx = [rdi]` — the first word of the slot-12 result;
4. with `flag=1` (our backtrace) `cmp rdx, -1; je IMG+0x4fb0e24` → thunk `IMG+0x2474870` →
   `IMG+0x2474500` → `int3` at `IMG+0x2474606`.

`IMG+0x10a330` is `sub rcx,rdx; bt rcx,0x37; setae al` — an **unsigned >= comparison predicate**
with an overflow guard. It is called after the abort thunk in the failure path, and on the
non-abort path to decide whether the state word lies in range. The brief's "expected deleter"
label is therefore wrong; the fn-ptr mismatch branch (`0x4fb0b1d..0x4fb0b27 → 0x4fb0ddd`) is
**not** the branch in our backtrace.

`-1` is used throughout the helper as the invalid/empty state sentinel for the slot-12 result
(`0x4fb0b0a`, `0x4fb0b4c`, `0x4fb0bdd`, `0x4fb0c06`, `0x4fb0d27`, `0x4fb0d58`, `0x4fb0d96`).

## Object identity

The table at `IMG+0x68929d0` is `.data`-initialised (`[0] = 0x1475e0e98`), but the bucket object
and its vtable live in BSS (`0x75e0e98` has no file bytes) and are filled at runtime. The slot-12
method therefore cannot be named from the file alone. E2 must read the **runtime** bucket object,
its vtable owner (title `IMG` vs one of our proxy modules) and `[rdi]` at the abort.

## Verdict: V-C (static trigger named, object identity NOT static)

- MEASURED: the trigger is **`[result of vtable slot 12] == -1`** with `flag=1`, not a deleter
  mismatch. V-DEL as stated in the brief is refuted for this backtrace.
- MEASURED: `0x10a330` = comparison predicate; `0x10a2a0` = context builder. Neither is a deleter.
- UNKNOWN: whether the verified bucket/result belongs to the title, to D3D12Core, or to one of our
  wrappers. The premature-free hypothesis (V-UAF) is still possible but is NOT measured here:
  the helper verifies a **table-mediated** object, not the raw ring pointer.
- E2/E3 must dump the runtime bucket object, its slot-12 function owner, the `[rdi]` state word,
  and our recent releases on the same thread before any lifetime gate is written.

PRECEDENT (larp `object.rs`/`heaps.rs`, GPL, contracts only): release by refcount and deferred
free are legitimate; a keepalive A/B is a diagnostic, not a production fix. No code changed.
