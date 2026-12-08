# D0 — hardware safety after the 90 C reboot

**MEASURED** (2026-12-08): CPU reached 90 C and the machine rebooted during a run
(Kernel-Power 41 at 12:17:54). Temperature sensors are not exposed here (WMI thermal zone and
thermal counters return no data), so the protocol uses indirect limits only. No hardware setting
was changed.

## What the runner now enforces (`tools/scratch/bounded_run.ps1`)

- **Load preflight**: `Win32_Processor.LoadPercentage` average > 85 -> `PREFLIGHT REFUSE`, exit 6.
  Read-only query, no load injected.
- **Cooldown after a run**: `-CooldownSec`, default **30 s** (was a 10 s settle sleep). It also
  serves as the settle time for the commit measurement.
- **Series cap**: `%TEMP%/rtc-run-series.json` counts launches; on the 4th launch the runner waits
  **120 s** and resets the counter. The count is written after the run, so a killed runner still
  counts.
- **`load_before=<%>`** in `summary.txt`.

## Evidence

- Gate: `verify.ps1` ALL PASS, flag lint OK (`verify.log`).
- Probe run `d0-safety` (pid 11176): `load_before=20`, cooldown applied, endpoint
  `IMG+0x5707b8c` (W-heap), `survival_ms=12984`, `reserve_windows=1`, all old guards 0.

## Owner action (not a code matter)

Check the PC cooling (dust, cooler seating, thermal paste, fan RPM under load). 90 C with a reboot
is a hardware risk; software only slows the schedule. If reboots repeat, stop the runs and fix the
cooling first.
