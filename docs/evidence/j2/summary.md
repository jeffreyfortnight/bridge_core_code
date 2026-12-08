# J2 verdict — resource/heap direct-call hole (MEASURED)

Scope: `RTC_DIAG_RES_WRAP` (`-DiagResWrap`), default OFF. Code at HEAD `3d9f93a`.
Commands: `tools/scratch/bounded_run.ps1 -Tag j2-reswrap-off1..3` (control) and
`-Tag j2-reswrap-on1..5` (gate ON). Full per-run evidence: `../j2-reswrap-off{1,2,3}/` and
`../j2-reswrap-on{1..5}/`; filtered views in each `typed-extract.txt`, raw in `typed.log`.
`j2-reswrap-on0-wrapper-crash/` is the superseded fake-object design and is excluded from the A/B.

## Measured A/B

| run | mode | wall | survival_ms | guards | `RESWRAP INVALID` | `DEVREMOVED` t_ms |
|---|---|---|---|---|---|---|
| off1..off3 | no res-wrap | `IMG+0x2474606` | 21313 / 21078 / 21703 | all zero, placed=226, committed=473, skipassert=2, sentinel=0, PAGENUM unaligned=0 | none (gate OFF) | 46361171 / 46412812 / 46464640 |
| on1 | +diag-res-wrap | `IMG+0x2474606` | 22016 | same | 2 | 46521593 |
| on2 | +diag-res-wrap | `IMG+0x2474606` | 20985 | same | 2 | 46573000 |
| on3 | +diag-res-wrap | `IMG+0x2474606` | 20828 | same | 2 | 46623875 |
| on4 | +diag-res-wrap | `IMG+0x2474606` | 23578 | same | 2 | 46677406 |
| on5 | +diag-res-wrap | `IMG+0x2474606` | 20781 | same (committed=474) | 2 | 46728234 |

Guards checked in every summary: `1d52fa1/555e3b1/f2cc4b/6eb888/51fbd71/344196/56b69=0`,
`sentinel=0`, `PAGENUM unaligned=0`, `skipassert` logged, `e1k=OPEN-fatal`, `fatal=22`.
No `RESWRAP high`, `RESWRAP no-orig` or canary text in any ON run: the vtable-hook design keeps
identity/inline state and does not perturb the endpoint.

## The named call (5/5 reproducible)

All five ON runs log exactly two HRESULT failures, both from one caller and both **before** the
device-loss/int3. Representative (on5):

```
E1K firsttick t_ms=46707609
DEV slot=0x85 (#26) texture dim=3 2048x2048 samples=1 placed hr=0x80070057
  -> committed state=0xc0 hr=0x0 res=0x2b3db0af2d0
RESWRAP INVALID t_ms=46708453 kind=4 slot=0x8 (Map) hr=0x80070057
  this=0x2b3db0af2d0 a=0x0,0xbc8befe860,0xbc8befefb0
  caller=game_scarlett_master.exe+0x5121894
DEV slot=0x85 (#27) texture dim=3 1024x1024 samples=1 placed hr=0x80070057
  -> committed state=0xc0 hr=0x0 res=0x2b3db0afc60
RESWRAP INVALID t_ms=46708484 kind=4 slot=0x8 (Map) hr=0x80070057
  this=0x2b3db0afc60 a=0x0,0xbc8befe860,0xbc8befefb0
  caller=game_scarlett_master.exe+0x5121894
DEVREMOVED at=IMG+0x2474606 reason=0x887a0001 t_ms=46728234
RESFR WALL rva=0x2474606 reason=0x887a0001 RESFR count=5487
```

`kind=4` = `ID3D12Resource`; slot `0x8` = `Map(Subresource=0, pReadRange, ppData)`.
The same pointer identity is confirmed across runs (#26/#27 committed-fallback textures, e.g.
on1 `0x15b691966e0`/`0x15b691940a0`, on3 `0x2374ebb1670`/`0x237714b1ff0`). Timing from
`E1K firsttick` to the first failing `Map`: 906 / 844 / 859 / 859 / 844 ms; from that `Map` to
`DEVREMOVED`: 20953 / 19985 / 19813 / 22547 / 19781 ms. No other HRESULT failure was logged
between them.

`RESFR` tail (256 entries) is dominated by slot `0xa` `GetGPUVirtualAddress` returns; it is a
return-capturing ring, not a failure list. The call-time text log is what names the failure.
`RESWRAP hook` count in on5 = 714: direct resource/heap traffic is real (the V-DIRECT hole from
the spec is confirmed); before this change it was invisible to the PC-call ring.

## Verdict

- **MEASURED, DoD met (named-call branch):** the first (and only) invalid direct resource/heap
  call before the loss is `ID3D12Resource::Map`, `hr=0x80070057`, `Subresource=0`, with measured
  `pReadRange`/`ppData` and caller `game_scarlett_master.exe+0x5121894`, on the two
  committed-fallback textures. Guards are not worsened in 3 OFF vs 5 ON runs.
- **MEASURED, refuted:** the original fake-wrapper design (`j2-reswrap-on0-wrapper-crash`, AV at
  `IMG+0x1cf336c` when a fake resource crossed into PC `CreateUnorderedAccessView`). The shipped
  diagnostic patches the real object's vtable pointer and keeps the PC core's inline state.
- **MEASURED, refuted for this path:** canary/inline-state overflow and real-pointer misuse are
  not the wall cause here; the wrapper did not close `IMG+0x2474606` (0/5 ON).
- **HYPOTHESIS:** PC rejects `Map` on these committed textures (default heap) while the console
  source treats them as directly mappable; a translated readback path is the likely fix shape.
  What would settle it: a gated A/B that provides mappable backing for those two textures and
  shows the wall moving with guards unchanged.
- **UNKNOWN:** whether this `Map` failure is the call that produced `GetDeviceRemovedReason =
  0x887A0001`. It precedes the loss by ~20-22 s, has a different HRESULT, and no further failure
  was logged in the gap. Do not present it as the proven cause of the device removal.

J2 does **not** close the E1k wall: every run still hits `0x2474606`, `e1k=OPEN-fatal`, so the
≥2 s post-`firsttick` survival criterion is not a PASS despite the raw `survival_ms ~21 s`.
Per the spec, R1 (C++ loader) may start **after this verdict**; no H3 or G3 gate is promoted.
