# J6 — checked-create ledger verdict (2026-12-09)

Instrument (S7): create-ring entries carry HRESULT (filled by the slot133 /
committed / committed3 override wrappers); successful creates add their
`alloc_info` size to a VRAM ledger dumped with the ring at DEVLOST/wall.

## ledger2 (`-DiagPcRing -DiagDevWatch`, wall `IMG+0x14a6390`)

Last 64 creates (all DEV 0x85): 63 x `ret=0x0`, 1 x `ret=0x80070057` — the
LAST entry before the wall: TEXTURE3D 2048x2048 depth=1 fmt=53 samples=1
flags=0x80300006 (DS|UAV after PC mask + C2 drop). Ledger:
`ok_count=412 ok_bytes=0x4efe0000` (size-known subset of 699 successful
creates; unknown-format descs are skipped by `for_desc`).

## diag1 (`-DiagPcRing -DiagTrace`, wall `IMG+0x1647d03`, new alternate endpoint)

Placed PC creates for dim=3 textures routinely return `0x80070057` and the
committed fallback succeeds (`state=0xc0/0x8 hr=0x0`) — that is the normal
P-0032 pool path, not a failure. The run dies on create #218
(1280x2560): placed `0x80070057` -> committed fallback `hr=0x8007000e`
(E_OUTOFMEMORY), res=NULL, immediate title assert `IMG+0x1647d03`.
95 OOM lines in the run, mostly `CreateComputePipelineState` (the known
D3D12Core `_com_error` throws, J4-style, tolerated by the title).

Confounder: machine free commit at run start was 12.31 GiB (session start:
14.4 GiB; STATUS era: ~30 GiB) and stayed 12.28 GiB after. The OOM may be
system-commit pressure rather than VRAM budget; the 2474606-family runs
earlier today committed 473 textures successfully at 13-14 GiB free. Do not
over-read a single run.

## Verdict

- The ledger works and gives per-create HRESULT + cumulative successful
  bytes on the trace-off stack. Forwarded creates are overwhelmingly clean;
  failures cluster exactly at the wall endpoints (each alternate endpoint
  is a title assert on a failed create: 14a6390 / 1647d03 family).
- The dominant 2474606 endpoint still shows NO failing forwarded create
  before DEVLOST (j5-pcring1) — its cause remains UNKNOWN.
- Machine free commit is drifting toward the runner floor (12 GiB):
  12.28 GiB stable after diag1. If it crosses 12, bounded runs refuse at
  preflight — check host background load before blaming the layer.
