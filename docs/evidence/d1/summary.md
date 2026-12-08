# D1 — the heap-open probe, fixed: PC slot 48 and the real region requirement

**MEASURED** (2026-12-08): `rustc -O tools/scratch/heap_open_probe.rs -o heap_open_probe.exe`,
then `.\heap_open_probe.exe` on the real PC device (no title, no proxy). Full stdout:
`heap_open_probe.log`.

## The C2 probe was invalid — corrected here

The C2 probe called `v3.add(87)` on `ID3D12Device3`. 87 is the **console** slot from our
`table_map`; the PC vtable has ~50 entries, so that read past the table and returned `0xc200`
(garbage, not an HRESULT). The claim "a plain `VirtualAlloc(MEM_RESERVE)` region cannot be opened
by this API at all" was an artifact of that bug, not a measurement.

Production code was always right: `devwrap.rs` `PC_OPEN_EXISTING_HEAP_FROM_ADDRESS = 48`.
d3d12.h vtable arithmetic agrees: IUnknown 3 + ID3D12Object 4 + ID3D12Device 37 + Device1 3 +
Device2 1 → Device3[0] = slot 48. The probe now calls 48. (It also called slot 2 as
`EnableDebugLayer`, which is `Release`; corrected to slot 3.)

## Calibration (MEASURED, sanity passed before the matrix)

- `D3D12CreateDevice` hr=0; `QI(ID3D12Device3)` hr=0.
- **SANITY** `VirtualAlloc(NULL, 64 MiB, MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE)` →
  `OpenExistingHeapFromAddress` **hr=0 (S_OK)**. A wrong slot cannot pass this.

## Matrix — fresh 64 MiB reservation, PAGE_READWRITE, slot 48

| Region state | MBI at base | Open result |
|---|---|---|
| `MEM_RESERVE` only | `state=0x2000 protect=0x0` | `0x80070057` E_INVALIDARG |
| reserve + commit 64 KiB at base | base `0x1000/0x4`, rest reserved | `0x80070057` E_INVALIDARG |
| reserve + commit 64 KiB at +32 MiB | window committed, base reserved | `0x80070057` E_INVALIDARG |
| reserve + commit the FULL region | `state=0x1000 protect=0x4` | **`0x0` S_OK** |
| one-call `RESERVE\|COMMIT` (sanity) | `state=0x1000 protect=0x4` | **`0x0` S_OK** |

## VERDICT (MEASURED)

`OpenExistingHeapFromAddress` requires the **entire allocation region** covered by the heap to be
committed and readable (`MEM_COMMIT`, `PAGE_READWRITE`). A 64 KiB window — at the base or at the
placement VA — is not enough, and a pure reservation is refused. This confirms the HYPOTHESIS and
**explicitly refutes the C2 verdict**: the API does open reserved-then-committed regions; it just
needs the whole region committed.

Consequence for the wall: production commits only a 64 KiB window before the open
(`RTC_SLOT85_RESERVE_COMMIT`). That works for allocation bases that are already fully committed
(the common case) and fails for a fresh reserved base — exactly the 4/5 `IMG+0x5707b8c` runs.
Committing a whole multi-hundred-MiB console reservation is not acceptable (commit budget, and the
console model commits pages on demand), so the fix is D4a: on a heap-open failure, fall back to a
committed PC resource instead of aborting.
