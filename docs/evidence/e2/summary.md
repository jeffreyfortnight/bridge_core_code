# E2/E3 — cold drain context and per-thread Release ring (MEASURED, 2026-12-08)

One bounded launch on the current promoted stack: `-Tag e2-drain -DiagDrainCtx` (pid 10728,
`load_before=17`, `firsttick=1`, `survival_ms=23047`, `e1k=OPEN-fatal`, all closed-wall guards 0,
`0x2474606=12`). `RTC_DIAG_DRAIN_CTX` is DIAG-cold and default OFF; the dump is read-only, fires
once in the VEH at `IMG+0x2474606`, and never calls slot 12. Raw lines: `drain_10728.txt`.
Gate: `e2-verify.log` — `verify.ps1` ALL PASS (the first build attempt hit a transient `rustc`
ACCESS_VIOLATION with no source error; an unchanged retry passed — recorded, not hidden).

## What the dump says

- The 2-entry ring at `IMG+0x75ddb60` holds **small integers** `0x286` and `0x284`, not pointers.
  E1's "ring object" is therefore a tagged handle. Both have tag 0, so the E1 bucket lookup uses
  `IMG+0x68929d0[0]`.
- Runtime bucket = `0x7ff70b8e0e98`; `verified = [bucket+0x10] = 0x187b54f7b30`;
  `verified_vt = 0x7ffdd69c2070`, owner **`d3d12_xs.dll`** (our proxy); `verified_slot12 =
  0x7ffdd695a580`, owner also **`d3d12_xs.dll`**. The object the title verifies is ours, not
  title-side. The 4096-entry table's current slot is null (`idx=0x142, obj=0`), so the drain part
  (2) is not the trigger; part (1) verification is.
- Slot-12 result in `rdi = 0x1884436faa0`: **`[rdi] = 0xffffffffffffffff`** — exactly the `-1`
  sentinel that E1 named as the abort condition. The value at `[rdi+8]` is an unrelated word.
- E3 release ring on the SAME wall thread (tid 3516) has 13 recent entries, all with our vtable
  `0x7ffdd69c2580` and `prev=1` (wrapper refcount 1→0 before free). **None** of the `obj` or `real`
  values equals `verified=0x187b54f7b30` or `rdi=0x1884436faa0`.

## Verdict

- MEASURED: object identity = **our proxy module**; trigger = E1's `-1` state word. This makes a
  lifetime/UAF class plausible and rules out "title-side container with a foreign deleter" as the
  direct object identity.
- MEASURED: no same-thread recent release in the 16-entry ring correlates with the verified object
  or the slot-12 result. E3's strict same-run correlation is therefore **negative**; the earlier
  free could be older than 16 entries or on another thread.
- Overall: **V-C remains open**, narrowed to "our object, state word -1". The decisive test is the
  keepalive A/B in E4: if never freeing our real object removes `0x2474606`, premature free is
  confirmed; if not, the lifetime hypothesis is refuted and no keepalive-style fix is written.

No production flag or behaviour changed; `RTC_DIAG_DRAIN_CTX` is DIAG-cold, default OFF, and the
runner's `-DiagDrainCtx` is the only way to arm it.
