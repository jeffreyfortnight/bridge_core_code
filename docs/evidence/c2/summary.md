# C2 — targeted DS/UAV translation for the 3D-texture wall

Verdict source: C1 (`tex3d_probe.exe`, real PC device, MEASURED). DS|UAV conflict **and** illegal
UAV initial state on a DS resource. Both translations are gated `RTC_SLOT85_DEPTH_UAV_XLAT`,
default OFF: drop UAV only when DS is set, and map committed state 0x8 -> 0x10 for DS. No global
flag drop, no assert skip, no fake S_OK.

`verify.ps1` ALL PASS: `verify.log` (flag lint OK); new pure unit tests cover the two translations.

## A/B (one bounded run at a time; B3 gates ON in both arms)

| Run | Xlat | Endpoint | `14a6390` | Other guards | e1k |
|---|---|---|---|---|---|
| c2-on1 (13972) | ON | `IMG+0x5707b8c` | 0 | `5707b8c=12` | OPEN-fatal |
| c2-on2 (30576) | ON | `IMG+0x5707b8c` | 0 | `5707b8c=12` | OPEN-fatal |
| c2-on3 (29388) | ON | `IMG+0x5707b8c` | 0 | `5707b8c=12` | OPEN-fatal |
| c2-on4 (17104) | ON | `IMG+0x5707b8c` | 0 | `5707b8c=12` | OPEN-fatal |
| c2-on5b (20236) | ON, promoted defaults | `IMG+0x2474606` | 0 | all 0 | OPEN-fatal, survival 28.3 s |
| c2-off1 (2948) | OFF | `IMG+0x14a6390` | 12 | all 0 | OPEN-fatal |
| c2-off2 (24500) | OFF | `IMG+0x14a6390` | 12 | all 0 | OPEN-fatal |
| c2-off3 (3056) | OFF | `IMG+0x14a6390` | 12 | all 0 | OPEN-fatal |
| c2-off4 (1524) | OFF | `IMG+0x14a6390` | 12 | all 0 | OPEN-fatal |
| c2-off5 (20024) | OFF | `IMG+0x5707b8c` | 0 | `5707b8c=12` | OPEN-fatal |

`c2-on5` has no summary: the machine rebooted during that run (Kernel-Power 41 at 12:17:54);
it is NOT counted in either arm.

## Verdict (MEASURED)

- **C2's target wall is gone in 5/5 ON runs** and reproduced in 4/5 OFF runs. The gate is not a
  quality workaround: PC rejects DS|UAV as a hardware/runtime rule (C1); the colour twin is a P1b
  rendering concern, not part of E1k.
- The old `0x5707b8c` reappeared in 4/5 early ON runs with a different cause: a **fresh reserved**
  allocation base whose `OpenExistingHeapFromAddress` still returns E_INVALIDARG even after a
  64 KiB commit window (`c2-on1` log, slot #380). This is a NEW open wall in the same family, not a
  C2 regression. **CORRECTION (D1, MEASURED):** the `heap_open_probe.log` cited here was invalid —
  it called console slot 87 instead of PC slot 48. The corrected probe shows the API does open a
  committed region, but only when the **whole allocation region** is committed; a 64 KiB window is
  never enough. See `docs/evidence/d1/`.
- With the promoted B3 defaults, one ON run passed all old guards and reached `IMG+0x2474606`
  (`call qword [IMG+0x67939c8]; int3`, `fn_2474606.txt`, `window_20236_2474606.txt`). Cause UNKNOWN.
- E1k remains OPEN: no run has `survival_ms >= 2000` without a fatal.

## Hardware note

The CPU reached 90 C and the machine rebooted during c2-on5 (owner report + Kernel-Power 41).
No hardware settings were changed. Temperature sensors are not exposed here (WMI thermal zone and
thermal counters return no data), so subsequent runs were spaced by the runner's cooldown and
preceded by read-only load/commit checks.
