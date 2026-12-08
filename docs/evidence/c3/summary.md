# C3 — promote the proven B3 gates and bound the reserve-commit debt

**MEASURED:** `RTC_SLOT85_RESERVED_OK`, `RTC_SLOT85_RESERVE_COMMIT` and `RTC_ALLOC2_NO_POISON`
are now PRODUCTION defaults in `bounded_run.ps1`; the old paths stay reproducible with
`-NoReservedOk`, `-NoReserveCommit`, `-NoAlloc2NoPoison`. `docs/STATUS.md` Reproduction and
`docs/FLAGS.md` changed in the same commit, as the repository rule requires.

## Leak accounting (MEASURED)

The heap cache owns its entries for the process lifetime, so there is no honest eviction hook for
decommitting a per-placement 64 KiB window. Instead of claiming a release that does not happen:
- `RESERVE_WINDOWS` counts each successful `VirtualAlloc(MEM_COMMIT, 0x10000)` in the proxy;
- the count is logged once per commit and the runner reports `reserve_windows=N` in `summary.txt`;
- the OS frees all windows when the target process exits. Long-session debt remains explicit.

Observed counts: 0 in most runs, 1 in `c2-off5`. No window is leaked silently.

Control run `c2-on5b` used the promoted stack (no explicit B3 switches) plus `-DepthUavXlat`:
`5707b8c=abfe1b=34c0bd=14a6390=0`, endpoint `IMG+0x2474606`, `reserve_windows=0`.
`verify.ps1` ALL PASS: `verify.log`.
