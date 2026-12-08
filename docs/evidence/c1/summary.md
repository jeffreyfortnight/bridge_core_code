# C1 — local PC probe: the exact invalid field of the 768x768x6 R16_TYPELESS 3D texture

**MEASURED** (2026-12-08): `rustc -O tools/scratch/tex3d_probe.rs -o tex3d_probe.exe`, then
`.\tex3d_probe.exe` on the real PC device (no title, no proxy). Full stdout in `tex3d_probe.log`.
`rtc_probe_control.txt` / `rtc_probe_control_flags0.txt` are the existing `rtc-probe --control`
cross-checks that exposed the console-flag validation message.

## Calibration (MEASURED, all S_OK before the matrix)

- `D3D12GetDebugInterface` + `EnableDebugLayer`, `D3D12CreateDevice` hr=0, default adapter.
- `CreateDescriptorHeap(14)` hr=0 (the P-0029 anchor).
- `CreateCommittedResource(27)` on a 64 KiB buffer with `Layout=ROW_MAJOR(1)`, node masks 1/1:
  flags=0 hr=0, flags=0x4 (UAV) hr=0. Without ROW_MAJOR the buffer is itself E_INVALIDARG.

Brief corrections applied before running (all MEASURED from this repo, not guessed): slot is **27**,
not 26 (`devwrap.rs`, `rtc-probe`); `IID_ID3D12Resource = {696442be-a72e-4059-bc79-5b5c98040fad}`,
not the placeholder; `D3D12_HEAP_PROPERTIES` node masks must be 1/1; the debug object must stay alive.

## Matrix — 3D 768x768x6, format 53 (R16_TYPELESS), Layout=UNKNOWN

| Flags | state=0 (COMMON) | 0x10 (DEPTH_WRITE) | 0x400 (COPY_DEST) | 0x8 (UAV) |
|---|---|---|---|---|
| `0x6` DS\|UAV | E_INVALIDARG | E_INVALIDARG | E_INVALIDARG | E_INVALIDARG |
| `0x2` DS only | **S_OK** | **S_OK** | **S_OK** | E_INVALIDARG |
| `0x4` UAV only | **S_OK** | E_INVALIDARG | **S_OK** | **S_OK** |
| `0x0` | **S_OK** | E_INVALIDARG | **S_OK** | E_INVALIDARG |

Control: 2D-array 768x768x6 with these flags at state=0 returned E_INVALIDARG in all three variants;
it does not change the verdict and is not used as a gate. Format variants of 3D flags=0x4 state=0x8
(53, 54, 10) all returned S_OK, so the format is not the cause.

## VERDICT (MEASURED)

**DS|UAV conflict + illegal committed state — both apply.**

1. `ALLOW_DEPTH_STENCIL | ALLOW_UNORDERED_ACCESS` (0x6) is rejected on this 3D texture for every
   tested state; removing UAV (0x2) or DS (0x4) makes the create valid. This matches the larp
   `host_desc` pattern (PRECEDENT, GPL — contract only).
2. Even after removing UAV, state `0x8` (UAV initial state) is illegal for a DS resource. The title's
   committed path currently passes `state_for_layout(3) = 0x8`, so a flags-only fix would still fail.
   Legal states for `flags=0x2` here are `0`, `0x10`, `0x400`; use `0x10` (DEPTH_WRITE, larp
   `host::legal_for` pattern) for the depth texture.

C2 must therefore apply BOTH targeted translations: drop UAV **only when DS is set**, and legalize
the committed initial state for DS resources. No global flag drop, no assert skip, no fake S_OK.
