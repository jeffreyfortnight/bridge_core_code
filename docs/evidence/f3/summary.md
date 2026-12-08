# F3 — mirror-sentinel suppression REFUTED (MEASURED, 2026-12-08)

F2 measured that `mirror_poller` writes `u64::MAX` from PC `GetCompletedValue` into our fence mirror.
A gated `RTC_FENCE_GPUADDR_FIX` suppressed only that store (default OFF; the mirror kept its last
valid value, initially 0). A/B on the promoted stack, D0 limits, strictly serial:

| run | gate | `2474606` | guards | `survival_ms` | mirror at abort |
|---|---|---:|---|---:|---|
| f3-fix-on1 (pid 25016) | ON | 12 | all 0 | 21750 | not dumped |
| f3-fix-on2 (pid 19260) | ON | 12 | all 0 | 22203 | not dumped |
| f3-fix-on3 (pid 20716) | ON | 12 | all 0 | 22125 | not dumped |
| f3-diag1 (pid 25084) | ON + cold dump | 12 | all 0 | 22094 | **`0x356` (valid)** |

Gate: `verify.log` — `verify.ps1` ALL PASS. Raw diagnostic: `diag1_mirror.txt`.

## Decisive diagnostic

With the gate ON the cold dump shows our mirror holding a valid value while the wall still fires:

```
F2 verified=0x2213dbefbb0 ... kind=2 real=0x22139187e60 ... aux=0x2146375f6c0 mirror=0x356
DRAIN slot12_result rdi=0x99c [rdi]=0xffffffffffffffff ...
```

The gate demonstrably works (mirror `0x356`, not `-1`), yet `IMG+0x2474606` is still hit 12 times.
Therefore the `-1` read at the int3 register is **not** our fence mirror: `rdi` at the trap is a
clobbered small value (`0x99c`) from the abort reporter path. E2's earlier `[rdi] = -1` was a
snapshot of that register, not proof that the title compared the mirror. F2's trace still correctly
names the poller's `-1` writes, but suppressing them does not remove the wall.

## Verdict

**The mirror-sentinel fix hypothesis is REFUTED**: 0/4 runs with the gate ON remove the wall, and
the decisive run proves the checked value is not the mirror. F1 (slot 12 = `fence_get_gpu_address`,
Kind=Fence) and F2 (poller writes `-1` from a stale PC fence) remain MEASURED facts; the causal
claim built on them does not. No production fix exists for this wall.

The gate, its code branch, its unit test, its runner switch and its flag-registry row were
**deleted** after the measurement. The final tree is byte-identical to the F2 state (`git diff
--stat` empty). No fake `S_OK`, no skip-assert, no quality reduction, no new leak.

## Next measurement (not a fix)

Capture the value actually compared at `IMG+0x4fb0b4c` **before** the abort thunk runs (cold,
read-only, no call into the title), or otherwise name a different trigger. Reading `rdi` at the
int3 is proven unreliable here. No gate until that verdict exists.
