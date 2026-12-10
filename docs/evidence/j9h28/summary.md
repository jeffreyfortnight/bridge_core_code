# J9h28 — last-session discriminators closed (2026-12-09/10)

Runs in this directory set were produced by the previous session and were never committed with a
verdict. This file records the verdicts and closes the scaffolding. All runs are MEASURED by
`tools/scratch/bounded_run.ps1`; `summary.txt`/`mode.txt`/`typed-extract.txt` in each
`docs/evidence/j9h*-<tag>/` directory are the raw record.

Baseline reference for "the wall" in this file: `IMG+0x2474606`, `0x887A0001`, survival ~38-51 s
(the production endpoint). Any run whose wall is `IMG+0x247af2d` died at the console 2 MiB span
assert during init (the known perturbation endpoint, see `RTC_SPAN_SKIP_ASSERT`) and carries no
information about the latch.

## Verdicts

| Discriminator | Runs | Wall | Verdict |
|---|---|---|---|
| `RTC_DEV_ROOTSIG_CACHE` (forward the first root-sig blob for every create) | `j9h-rscacheA` | `0x247af2d`, firsttick=0 | REFUTED as a discriminator: endpoint moves to the init span assert, so the flag perturbs init instead of isolating the latch. Deleted unmerged. |
| `RTC_DIAG_REALDEV_SINK_SLOTS=24` (sink real-device slot 24 in the generic trampoline) | `j9h-rdsink24A/B` | `0x247af2d` x2, fatal 5/6 | REFUTED: both runs die at the init endpoint; the sink is a perturbation, not a discriminator. Deleted unmerged. |
| `RTC_DIAG_HRDR2_SKIP` (skip the checkpoint queue-create with E_FAIL) | none | — | Never run. The HRDR2 DR0 instrument is retired (the checkpoint object is identified as the real D3D12Core device via DXGI `GetDevice`; the retry loop x VEH tax is the reason the skip could not be armed cleanly). Deleted unmerged, unmeasured. |
| `RTC_DIAG_QCREATE_SINK_AFTER=6` (fail late real-device queue creates, no forward) | `j9h-sinkA/B/C1` (perturbed), `j9h-sinkD` (endpoint-preserving: `-DiagPcRing -DiagRealDevHook`) | `j9h-sinkD` = `0x2474606`, survival 41.7 s, guards `2474606=13`, `131a2ad=28` | REFUTED: with every late real-device queue create sunk the latch is unchanged. The device removal is not triggered by a forwarded queue create. Flag deleted with the S5 purge. |
| PSO blob capture for offline replay (`RTC_DEV_COMPUTE_PSO_DUMP` + root-sig dump) | `j9h-psocapA/B` | `0x2474606`, 38.0/38.4 s | Tool retired: the blobs were captured, but the offline replay probe (no SEH) is killed by the driver throwing a C++ exception on the recorded root/blob pairings. In-game the title catches those throws itself (`CPPTHROW` ~1450/run). No offline oracle for PSO. |
| `RTC_DIAG_WARP` (real device on the WARP adapter) | `j9h-warp1` (TIMEOUT 180, free 17.3 GiB) | `0x2474606`, survival 38.3 s, firsttick=1 | **Differential result, not yet a 5/5 verdict**: WARP reaches the SAME flip at the same place. The latch therefore reproduces on the software rasterizer and is not an NVIDIA-only deferred-validation artefact — it is an invalid call at the runtime/API level. `j9h-warpB/B2` (free commit 12-13 GiB) died at the init endpoint and are the confounded pair already recorded in STATUS. |

## Notes that matter for the next step

- The scatter wall `IMG+0xf2cc4b` accounts for most of the short runs in this set (~2-3 s survival,
  `j9h-scat*`, `j9h-rowmaj*`, `j9h-dsrv4..8`, `j9h-arr1`, `j9h-blind1`, `j9h-aln2`). It is the
  intermittent ~1/3 early-death family, not the `0x2474606` wall.
- `j9h-hrdr4A` (DR0 on `D3D12Core::CreateCommandQueue`, production stack) reproduced the production
  endpoint at 41.9 s with `firsttick=1`: the cold DR0 does not move the wall.
- Row-major layout A/B is closed for all three layout forms (`j9h-rowmaj*`): every form flips.

## What was reverted

The uncommitted experiment code for the three rows above (`devwrap.rs` sink-slot helper +
root-sig cache + root-sig blob dump, `diag_veh.rs` HRDR2 skip, the `q1_probes.rs` offline PSO
replay probe, the runner switches and the FLAGS rows) was **deleted without being merged**: the
policy (AGENTS §6a) is that a refuted discriminator does not sit in the tree "just in case".
Re-measuring any of them requires new code and a new measurement, not memory.
