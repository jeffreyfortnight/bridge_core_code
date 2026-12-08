# F1 — MAP-resolve of the slot-12 function (MEASURED, static, image READ ONLY)

Inputs: E2 runtime addresses `slot12fn = 0x7ffdd695a580`, `verified_vt = 0x7ffdd69c2070`,
owner `d3d12_xs.dll`; current `proxy-out/d3d12_xs.dll.map` (rebuilt after E4 with the same source
state — the keepalive code was deleted and `verify.ps1` passed). No game launch in F1.

## Resolution

```
python tools/resolve_rva.py proxy-out/d3d12_xs.dll.map 0x3a580
0x3a580  _RNvNtCs2B7vByQAvL_9rtc_proxy7objwrap21fence_get_gpu_address  +0x0

python tools/resolve_rva.py proxy-out/d3d12_xs.dll.map 0xa2070
0xa2070  _RNvNtCs2B7vByQAvL_9rtc_proxy7objwrap6TABLES  +0xa20
```

Runtime base `0x7ffdd6920000` is consistent for both addresses. `KindTables` stride =
`160*8 (vtbl) + 8 (pc_slots) + 4 (Once) = 1292`, rounded to 1296 = `0x510`; `0xa20 / 0x510 = 2`,
and `Kind::Fence = 2` (`objwrap.rs`). So the verified object uses the **Fence** vtable and its slot
12 is `objwrap::fence_get_gpu_address` at offset +0 — not a forward stub of another Kind.

## Console contract (GDKX `d3d12_xs.h`, MEASURED header count)

`D3D12Pageable_Function_Table` = 8 slots; `D3D12Fence_Function_Table` adds
`GetCompletedValue` (8), `SetEventOnCompletion` (9), `Signal` (10); `D3D12Fence1_Function_Table`
adds `GetCreationFlags` (11) and **`GetGpuAddressX` (12)**, returning
`D3D12_GPU_VIRTUAL_ADDRESS` — the GPU-visible address at which the fence value is written.

Our `fence_get_gpu_address` instead allocates a CPU `AtomicU64` mirror (`w.aux`), registers it with
`MIRRORS`, starts a 500 µs poller that stores `fence_completed(real)` (PC `GetCompletedValue`, slot 8)
into it, and returns the CPU pointer to that mirror. The title reads `[returned pointer]`, which is
why E1's `[result] == -1` test is a **mirror value** check. PRECEDENT larp uses a real GPU-visible
fence address; our CPU mirror is a translation with a documented lag/semantic debt.

## Verdict: V-FENCE

The slot-12 method and the object Kind are named by MAP + source + GDKX, not guessed. E2's
`[rdi] = -1` therefore means **somebody wrote `u64::MAX` into the mirror**. Candidates for F2:
`mirror_poller` storing `fence_completed(real) == u64::MAX`, or `set_fence_mirror` called with `-1`
from the signal path. V-FWD (wrong console→PC remap) is refuted for this object. No code changed.
