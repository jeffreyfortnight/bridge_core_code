# H1 — real device-loss reason and the 0xba37b1 slot (MEASURED)

## Cold reason at the wall

Added a cold, read-only `device_reason_public()` over the single cached PC device and one
`DEVREMOVED` line from the gfx_x VEH at `IMG+0x2474606` (no new flag, no title call). One bounded
launch on the promoted stack: `h1-devreason`, exit 2147483651, wall `IMG+0x2474606=13`,
all guards 0, `survival_ms=24953`, `e1k=OPEN-fatal`.

```text
DEVREMOVED at=IMG+0x2474606 reason=0x887a0001 t_ms=14703140 tid=27340
```

`0x887A0001` is `DXGI_ERROR_INVALID_CALL` (Windows SDK `shared/winerror.h:58229`). This is the
REAL device-removal reason, not the downstream `0x887A0005 DEVICE_REMOVED` seen at the vtable call.
The backtrace in this run is the fence branch A (`IMG+0x4fb0e29 <- IMG+0x4fb0ac4`), while the G3
run with the clamp reached the wall through `IMG+0x4e9b68d <- IMG+0xba37bd`. Both are symptoms of
a device that is already lost. Exact lines: `devremoved_excerpt.txt`.

## Static name of the 0xba37b1 call

`ba3790_80.txt` / `ba3760_entry.txt` / `4e9b660_60.txt`:

- Function entry `IMG+0xba3770`; outer object fields `dword[+8] * (word[+0xc] & 0xfff)` form
  `D3D12_RANGE.End` (Begin=0) at `[rsp+0x30]`.
- `IMG+0xba37aa` loads `rcx = [outer+0x60]`, `IMG+0xba37ae` loads its vtable, and
  `IMG+0xba37b1` calls `[vtable+0x40]` = **vtable slot 8**.
- In Windows SDK `um/d3d12.h` the `ID3D12Resource` vtable starts after IUnknown(0-2),
  ID3D12Object(3-6) and ID3D12DeviceChild(7), so slot 8 is **`ID3D12Resource::Map`** and slot 9
  (`[rax+0x48]` at `IMG+0xba3817`) is `Unmap`. Arguments: `Map(this, Subresource=0, &range,
  &data)`. This is a PC resource (raw pointer from its vtable), called by the title to read data.
- The HRESULT is kept in `ebx` and passed to validator `IMG+0x4e9b660`, which aborts when
  `(hr + 0x7785fffb) <= 0x1b` and bit `(hr + 0x7785fffb)` of `0x08000007` is set; both
  `0x887A0005` and `0x887A0001` are in that set. The call merely reports the loss; it is NOT fixed.

## Verdict / direction

**MEASURED** real reason: `INVALID_CALL (0x887A0001)`. **MEASURED** `IMG+0xba37b1` =
`ID3D12Resource::Map` on a PC resource. This points to an invalid PC call/command made before the
loss (H2 must name it from the GPU ring), not to a proven GPU hang/TDR. No root fix is written in H1.
`verify.ps1` ALL PASS in `verify_build.log`.
