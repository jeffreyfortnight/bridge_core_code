# J3b — Map on the D4a committed fallbacks: A/B verdict (Map is NOT causal)

Question (QWEN_OUTPUT33 §2): does the direct `ID3D12Resource::Map` failure on the two
committed-fallback textures cause the PC device removal (`0x887A0001`)?
Answer: **no** — with the PC `Map` never issued, the wall does not move (9/9 runs), and both
honest upload translations are rejected by the PC API on these exact textures. J3b therefore
closes as a **verdict**, not as a shipped fix: `Map` stays a correctness defect for P1b/P4.

All runs: production stack + `-DiagResWrap`, one bounded launch at a time
(`tools/scratch/bounded_run.ps1`, preflight >= 12 GiB, 60 s kill, 10 s cooldown).
Guard set identical in every run below: `1d52fa1..14a6390 = 0`, `sentinel=0`,
`pagenum_unaligned=0`, `skipassert=2`, `placed=226`, `committed=473..474`.

## Family 1 — Map/Unmap wrapper (gate `RTC_RES_MAP_STAGING`)

3 OFF vs 5 ON. The gate replaced resource vt slots 8/9; with the gate ON the PC `Map` was never
reached (0 `RESWRAP INVALID ... slot=0x8 (Map)` records vs 2 in every OFF run).

| run | PC `Map` `hr=0x80070057` | wall | survival_ms |
|---|---|---|---|
| j3b-mapstaging-off1 | 2 | IMG+0x2474606 | 29328 |
| j3b-mapstaging-off2 | 2 | IMG+0x2474606 | 22907 |
| j3b-mapstaging-off3 | 2 | IMG+0x2474606 | 22781 |
| j3b-mapstaging-on1 | 0 | IMG+0x2474606 | 21750 |
| j3b-mapstaging-on2 | 0 | IMG+0x2474606 | 21906 |
| j3b-mapstaging-on3 | 0 | IMG+0x2474606 | 21797 |
| j3b-mapstaging-on4 | 0 | IMG+0x2474606 | 22000 |
| j3b-mapstaging-on5 | 0 | IMG+0x2474606 | 22047 |

MEASURED: the endpoint is the same abort trap `IMG+0x2474606` with the `Map` failure removed.
The survival shift is not a causal signal — it moves in the opposite direction in family 2, where
the `Map` failure is still present.

## Family 2 — honest UPLOAD-heap backing (`MAPBACK`, DEFAULT retry)

4 OFF vs 5 ON. Creating the fallback on a `D3D12_HEAP_TYPE_UPLOAD` heap in
`GENERIC_READ (0xac3)` was rejected by the PC API on **474 of 474** attempts in every ON run:

    DEV slot=0x85 (#2) MAPBACK UPLOAD state=0xac3 hr=0x80070057 -> DEFAULT retry
    ... 474 occurrences in each of j3b-mappable-on1..5

So the retry path stayed DEFAULT, the console `Map` still failed 2x per run, and the wall was
unchanged 9/9: OFF 22000–22344 ms, ON 29000–29375 ms, endpoint `IMG+0x2474606` in all runs.
`j3b-mappable-off1` logged a doubled census (placed=452, committed=947, skipassert=4) — two
process logs in one file; excluded from the A/B count, guards still 0.

## Why no staging gate ships (MEASURED, `j3b-mapstaging-diag1..4`)

The instrumented wrapper (`RESMAP`) proved that the CPU route cannot deliver the data:

    RESMAP readback-unavailable t_ms=50951046 this=... range=Some((0, 4194304)) hr=0x80070057 -> zero-fill
    RESMAP stage t_ms=50951046 this=... sub=0 fmt=0x41 size=4194304 rp=2048 dp=4194304 read=... -> S_OK
    RESMAP commit t_ms=50951046 this=... sub=0 size=4194304 hr=0x80070057

- `ReadFromSubresource` -> `E_INVALIDARG` on these textures (read-mapping cannot be pre-filled).
- `WriteToSubresource` at Unmap -> `E_INVALIDARG` for both textures (`0x400000` at rp=2048 and
  `0x100000` at rp=1024), so nothing reaches the GPU.
- `CreateCommittedResource` on an UPLOAD heap -> `E_INVALIDARG` 474/474 (family 2).

A `Map` that returns `S_OK` while the commit failed is a fake success and is forbidden
(AGENTS §1). Keeping the honest `E_INVALIDARG` is therefore the correct production behaviour, and
the gate was removed instead of being shipped default-OFF as dead weight (AGENTS §6).

The four diag runs also had the PC `Map` intercepted (`-> S_OK` with a CPU buffer) and still hit
`IMG+0x2474606` at 22141/22453/22406/22438 ms — five more neutralised runs, same wall.

## Verdict

1. `Map` is **not** the cause of the device removal: 9/9 runs with the PC `Map` never issued keep
   the identical endpoint and the identical guard set.
2. No CPU staging translation is possible for these textures with the measured descs; the honest
   fix is a copy-queue upload (UPLOAD buffer + `CopyTextureRegion` + fence), which is P1b/P4 work,
   not an E1k lever.
3. V-DIRECT (J2) stands as the first named direct HRESULT failure, but it is a correctness defect
   with no measured contribution to `0x887A0001`.

Artifacts: `docs/evidence/j3b-mapstaging-{off1..3,on1..5}/`, `j3b-mappable-{off1..4,on1..5}/`,
`j3b-mapstaging-diag{1..4}/`, `docs/evidence/j3b/verify-mapstaging.log` (verify ALL PASS at the
time the gate existed).
