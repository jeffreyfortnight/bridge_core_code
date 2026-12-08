# G1 — static correction of branch A and the stale-fence contract (MEASURED, image READ ONLY)

Disassembly saved in `fn_4fb0b4c.txt`, `fn_10a2a0.txt`, `fn_10a2a0_epilogue.txt`, `fn_4fb0e24.txt`.

## Correction to F3's interpretation

- `IMG+0x10a2a0` (the context builder called from the verification helper at `0x4fb0afe`) begins
  `push rsi; push rdi` (`0x10a2a0/0x10a2a1`) and ends `pop rdi; pop rsi; ret`
  (`0x10a328..0x10a32a`). It **preserves rdi**. Therefore, after the call, `rdi` is still the result
  of `call [vtable+0x60]` — for our Fence wrapper, the address of its `AtomicU64` mirror.
- `mov rdx,[rdi]` at `0x4fb0b03` reads the mirror's first word; branch A is
  `cmp rdx,-1; je 0x4fb0e24` (`0x4fb0b4c/0x4fb0b50`), and `0x4fb0e24` calls the abort thunk with
  return address `0x4fb0e29` — exactly our recorded backtrace. So **branch A means `[mirror] == -1`**
  at the moment of comparison.
- F3's `rdi=0x99c` was captured at the int3, i.e. after the abort reporter had run; it is the LIVE
  register, not the compared one. F3's statement "the mirror is not compared" does **not** follow.
  What F3 did measure is still valid: suppressing `-1` in the mirror did not remove the wall.
  G2 must capture `rdx`/`rdi`/`[rdi]` at `0x4fb0e24` **before** the reporter.

## Console contract and stale-fence path

GDKX `D3D12Fence1_Function_Table`: slot 12 = `GetGpuAddressX`, returning `D3D12_GPU_VIRTUAL_ADDRESS`
of the location where the GPU writes the fence value. The title consumes that address and verifies
its value (`[address] == -1` aborts). Our `fence_get_gpu_address` translates this into a CPU
`AtomicU64` mirror updated by `mirror_poller` from PC `GetCompletedValue` (slot 8).
PRECEDENT larp (`crates/larp-gpu`, GPL, contracts only): a real GPU-visible fence value/address and
completed-value tracking; no CPU mirror with a polling lag. The mirror is a translation with a debt.

Our creation path is `create_fence_x` (PC device slot 36) → `bind_from_header(Kind::Fence, raw)` →
`wrap(Kind::Fence, raw)`; there is no `OpenSharedHandle` path for fences. F2 measured that `raw`'s
vtable belongs to `D3D12Core.dll`, `pc_slots=11`, and that PC `GetCompletedValue` returns
`u64::MAX` on all five title fences, while a fresh local PC fence (same vtable, flags 0 or 1)
returns 0 before Signal and 7 after. PC slots 8/10 are therefore correct; `-1` points to a
**stale/invalid real fence object** (D3D12Core reuse or a release outside our `w_release`). The
exact reason is not statically decidable from our code alone.

## Verdict: V-RACE / V-STALE (hypothesis, G2 decides)

Compatible model: the mirror is compared, and at the comparison instant it holds `-1` from the
poller's stale-fence read; by the time F3's cold dump ran milliseconds later, the poller had
already written a valid value (`0x356`). An alternative is a different compared object/value.
Both are resolved by the cold DR capture at branch A in G2. No code changed in G1.
