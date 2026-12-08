# G4 — docs sync; E1k NOT tagged, new wall named (MEASURED)

`tools/verify.ps1` ALL PASS and `flag_lint: OK` in `verify.log`. STATUS, FLAGS, SKILL §5 and
ROADMAP now agree with code and `bounded_run.ps1`: `RTC_DIAG_VERIFY_CTX` and
`RTC_FENCE_MIRROR_MONOTONIC` are explicit OFF by the runner, with `-DiagVerifyCtx` /
`-FenceMonotonic` as the only way to arm them.

No HISTORY line was added: no wall closed in G1–G3. No phase tag was created: E1k's gate
(`E1K firsttick` + ≥2 s survival on all threads, 5/5) is not met.

Measured state: `IMG+0x2474606` is still the endpoint. Its fence branch A
(`rdx=-1`, `[rdi]=-1` at `IMG+0x4fb0e24`) is removed by the unpromoted monotonic gate, but the
same int3 then arrives via `IMG+0x4e9b68d <- IMG+0xba37bd` with `DXGI_ERROR_DEVICE_REMOVED
(0x887a0005)`. That is the named next wall; no fix is guessed for it.
