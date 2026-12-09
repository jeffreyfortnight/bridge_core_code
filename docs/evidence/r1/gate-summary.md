# R1 gate — C++ launcher 3/3, guards identical to the Rust oracle

Question: does the C++ launcher (`build/msvc-release/bridge_launcher.exe`) reproduce the oracle's
measurement? Yes, 3/3: same endpoint, same guard set, same census.

All runs: production stack from `tools/scratch/bounded_run.ps1`, one bounded launch at a time
(preflight >= 12 GiB, 60 s kill, 10 s cooldown), `-CppLauncher`. The C++ launcher is the port of
`rtc-launcher` (identity sha256/size, child env block with `proxy_dir` on PATH + `RTC_PROXY_DIR`,
`CreateProcessW(SUSPENDED)`, entry spin, remote `LoadLibraryW` + `rtc_layer_bootstrap`, run timeout,
hang dump, handles closed before the 8 s COMMIT sample, `TARGET`/`COMMIT` lines) plus the R1
`crash`/`proxy_bridge` ports.

| run | wall | survival_ms | placed | committed | scatter | guards | skipassert | sentinel | pagenum_unaligned |
|---|---|---|---|---|---|---|---|---|---|
| r1-cpp1 | IMG+0x2474606 | 20797 | 226 | 473 | 32 | all 0 | 2 | 0 | 0 |
| r1-cpp2 | IMG+0x2474606 | 19984 | 226 | 473 | 32 | all 0 | 2 | 0 | 0 |
| r1-cpp3 | IMG+0x2474606 | 20781 | 226 | 473 | 31 | all 0 | 2 | 0 | 0 |
| oracle (Rust, j2/j3b set) | IMG+0x2474606 | 21k-29k | 226 | 473..474 | 31-32 | all 0 | 2 | 0 | 0 |

Guard set: `1d52fa1 555e3b1 f2cc4b 6eb888 51fbd71 344196 56b69 5707b8c abfe1b 34c0bd 14a6390` all 0
in every run; `2474606` counted separately as the wall family (13/13/13). Exit code `0x80000003`
(`2147483651`), `timeout=False` in all runs. `firsttick=1`, `e1k=OPEN-fatal` — the wall is unchanged,
as required for a loader-parity gate (R1 is a foundation, not an E1k lever).

The `fatal` counter is not a guard: it counts every per-thread `VEH code=0x80000003` line, and it
varies between identical runs (22/22/10 here; the 17-run j2/j3b oracle set contains 22 x14, plus
0/9/10). The process exit code and the endpoint agree.

`launcher.out.txt` (r1-cpp1) shows the C++ launcher's own contract: `IDENT sha256 e95020b2…`,
7 `proxy ok` lines, `PREFLIGHT free_commit=… required_mb=8192`, `PREFLIGHT verdict=OK`,
`T0 tick_ms=…`, `target pid 13364`, `image base … entry point …`, `reached entry point after 31 ms`,
`TARGET exit_code=2147483651 hex=0x80000003`, `COMMIT free_before_mb=18963 free_after_mb=19013`.
No `launcher.err.txt` content in any run.

## Evidence-validity fix found by this gate

One intermediate run (r1-cpp4, discarded) reused a PID from an earlier run; the proxy typed log is
per-pid and append-only, so the parser read two runs at once (`placed=452` instead of 226,
`committed=946`, `firsttick=2`). `bounded_run.ps1` now clears stale `%TEMP%/rtc-typed-*.log` files
before launch (one bounded run at a time, so no live writer can exist). The three runs above are
post-fix and single-run.

Artifacts: `docs/evidence/r1-cpp{1,2,3}/{summary.txt,mode.txt,launcher.out.txt,launcher.err.txt}`,
`docs/evidence/r1/verify-gate.log` (full `tools/verify.ps1` ALL PASS, ctest 22/22).
