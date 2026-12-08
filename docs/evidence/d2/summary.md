# D2 — static name of the fatal trap `IMG+0x2474606`

**MEASURED** (2026-12-08, image READ ONLY): `tools/disasm.py`, `.pdata` bounds, a rip-relative
reference scan of `.text`, PE section map, GDKX header `d3d12_xs.h`. Dumps in `fn_*.txt`.

## What the trap actually is

The function is `IMG+0x2474500..0x247461e`. It is **not** a create check. It:

1. sets a byte at `IMG+0x75e7620` (BSS) to 1,
2. checks `cmp byte [IMG+0xa943999], 1; jne IMG+0x2474606`,
3. calls `[IMG+0x67939c8]` with `rcx=0` twice, then later with the saved return value,
4. builds a 0x80-byte message (four `vmovups` from `IMG+0xa943838..0xa943898`),
5. calls two virtual methods on globals, then `IMG+0x67939c8` again,
6. `int3`.

`IMG+0x67939c8` is a slot in a **runtime-resolved API pointer table**: its static value
`0x67965c8` points at a length-prefixed string `"SetUnhandledExceptionFilter"` (the neighbouring
slots name `"UnhandledExceptionFilter"`, `"CloseHandle"`). Calling it is only possible after the
loader/resolver patches the slot, so the static value is an unresolved name, not a function.
The call/restore pattern plus the message build is an **abort/terminate path**, and the `int3` is
its termination trap.

**The trap fires on entry**: `IMG+0xa943999` is BSS (zero in the file, `.data` past `SizeOfRawData`)
and a scan of every rip-relative writer form (`C6/C7/88/89/48 89/48 C7`, `lea`) finds **no writer
in `.text`**. So `jne IMG+0x2474606` is taken on the first call: the handler traps before it can
report anything. The abort is therefore a *secondary* trap — the process was already on a fatal
path, and the reporter short-circuits.

## Call chain (from the B4 stack, resolved through `.pdata`)

`IMG+0x2474500` (abort) ← thunk `IMG+0x2474870` (`jmp 0x2474500`) ← `IMG+0x4fb0e24` inside
`IMG+0x4fb0ad0..0x4fb0e84` ← `IMG+0x4fb0a90` (builds a 0x38-byte struct with function pointer
`IMG+0x10a330`, a range/comparator helper) ← `IMG+0x4fb0a50` ← `IMG+0x2474740..0x2474869`.

`IMG+0x2474740` is a **deferred-release drain**: it stores a pointer in a ring at `IMG+0x75ddb60`,
bumps counters at `IMG+0xa9437ac/b0/b4`, then walks a 4096-entry table at `IMG+0x75d5b60` and calls
`[vtable+8]` on every non-null entry. The abort happens inside the container/algorithm helper
`IMG+0x4fb0ad0` (it starts with a virtual call `[rax+0x60]` and compares a stored function pointer
against `IMG+0x10a330`), i.e. an STL-style verification failure during that drain.

## Queue slot 0x23 — named

Header-counted from `D3D12CommandQueue_Function_Table` (base `D3D12Pageable_Function_Table` = 8):

| slot | method |
|---|---|
| 0x0a | ExecuteCommandLists (implemented) |
| 0x10 / 0x11 | Signal / Wait (implemented) |
| 0x12 / 0x13 | GetTimestampFrequency / GetClockCalibration (implemented) |
| 0x1c | GetDesc (implemented) |
| 0x20 | PresentX |
| 0x22 | Signal2X |
| **0x23** | **ExecuteCommandLists2X** — `(queue, Count, ppCommandLists, Token, Flags)` |
| 0x24 / 0x25 | EnableLiveDebuggingX / WaitX |

So the last logged line before the wall (`OBJ QUEUE slot=0x23 ... E_NOTIMPL`) is the title asking
for the **frame-pipeline-token submit**. The proxy's queue table implements 0x0a/0x0e/0x0f/
0x10/0x11/0x12/0x13/0x1c and falls through to the generic `E_NOTIMPL` for 0x23.

## VERDICT: V-C (unclear statically), with V-A as the leading hypothesis

- The trap is an abort/terminate reporter, and its trigger is an STL-style verification failure in a
  deferred-release drain — **not** a failed `CreatePlacedResource`.
- `ExecuteCommandLists2X` is a real, named, unimplemented submit path and the last logged call, but
  the abort stack does not prove it caused the verification failure. A failed submit can leave the
  title's frame-pipeline bookkeeping inconsistent, which fits, but that is a hypothesis.
- D3 must measure the wall thread's last calls. No fix is claimed here.

PRECEDENT note (larp, GPL — contracts only, `crates/larp-gpu/src/queues.rs` read via GitHub):
larp has no `ExecuteCommandLists2X` and no frame-pipeline token; its queue layer maps the title's
graphics/compute submissions onto two PC queues and sends them with the PC `ExecuteCommandLists`.
So the precedent for slot 0x23 is "translate the submission onto the PC submit", not "implement a
console token".
