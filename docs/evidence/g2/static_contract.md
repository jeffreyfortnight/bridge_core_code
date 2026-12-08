# G2 static contract (MEASURED, image READ ONLY; headers/public SDK)

## Exact DR0 target and caller filter

- `static_branch.txt`: `04fb0b4c cmp rdx,-1`; `04fb0b50 je 0x144fb0e24`.
- `static_abort_call.txt`: `04fb0e24 call 0x142474870`; return `04fb0e29` is the recorded
  backtrace. `static_abort_thunk.txt`: thunk jumps to IMG+0x2474870 -> `static_abort_body.txt`
  sets a flag at IMG+0x75e7620 and reloads `rdi` from IMG+0x67939c8 at `0247452e`, so the live
  register at the int3 is provably not the compared one.
- `static_call_site.txt`: `04fb0aec call [rax+0x60]` (our slot 12); return address **0x4fb0aef**.
- `static_return_path.txt`: `04fb0b03 mov rdx,[rdi]`, then a second `cmp rdx,-1` at `04fb0b0a`
  (different abort target). G2 arms only the exact backtrace branch `0x4fb0e24`.
- `on_fence_verify` therefore scans the stack for the exact return address `IMG+0x4fb0aef`
  before arming; that keeps the DR on the verifying thread and off creation-time callers.

## CONTEXT offsets (public header, not guessed)

Windows SDK `C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\um\winnt.h`,
`CONTEXT` (AMD64), lines 4215-4277. `descalloc.rs` uses the same 0x48/0x68/0x70/0x88/0x98
values. Derived offsets:

| field | offset |
|---|---|
| ContextFlags | 0x30 |
| Dr0 / Dr6 / Dr7 | 0x48 / 0x68 / 0x70 |
| Rdx / Rsp | 0x88 / 0x98 |
| Rsi / Rdi | 0xa8 / 0xb0 |
| R12 / R14 | 0xd8 / 0xe8 |
| Rip | 0xf8 |

**Correction to the task draft:** its `R14 = 0xd0` is actually `R11`. G2 uses `0xe8`
(and `R12 = 0xd8`, not 0xd0). `0x4d0` is the full 1232-byte CONTEXT size.

## One cold point, not mass arming

`RTC_DIAG_VERIFY_CTX=1` only. DR0 is local-exec, LEN/RW=00, armed once after the verifier
caller check; no foreign local enable is overwritten. The VEH claims the exception only when
DR6 bit 0 is set **and** RIP is `IMG+0x4fb0e24`, then clears DR6 and disables DR0 in the same
context (one-shot). No image byte is written and no other debug register is touched.
