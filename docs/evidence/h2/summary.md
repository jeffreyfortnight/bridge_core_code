# H2 — device-loss watchdog + GPU ring (MEASURED, root NOT yet proven)

New DIAG-cold facility `RTC_DIAG_DEV_WATCH` (default OFF, `-DiagDevWatch`): one 200 ms poller
logs only the first `0 -> nonzero` PC `GetDeviceRemovedReason` transition plus a compact process-
wide ring of the last 16 GPU-relevant events (EXEC, SIG, WAIT, FALLBACK, SUBST). SIG/WAIT/SUBST
bursts are coalesced so a submit is not pushed out by fence signals. Run 1 showed a SIG flood,
run 3 exposed a dump-index bug; both were fixed and run 4 is the valid measurement. `verify.ps1`
ALL PASS in `verify_build4_retry.log`.

## Run 4 (valid ring)

- `E1K firsttick t_ms=15777031`
- `DEVREMOVED ... reason=0x887a0001 t_ms=15800906`
- `DEVLOST t_ms=15801468 reason=0x887a0001 recent_gpu:[ SUBST(51) @15774046; SIG(411) @15790859;
  FALLBACK res=0x14d2c596ff0 gpu_va=0 @15790875; SIG(359) @15800906 ]`

Exact lines: `devwatch_excerpt.txt`, `run4_console.txt`. First loss is detected **24.4 s after
firsttick**. The D4a committed fallback was created **10.6 s before** the detected loss; the
compute-substitute PSO burst was created **3.0 s before firsttick**. No `EXEC` event exists in the
ring: this title never calls our PC `ExecuteCommandLists` slot 0x0a (console 0x23 remains
E_NOTIMPL), so no GPU submit is visible through our wrapper.

Run 2 agrees on shape: reason `0x887a0001`, SUBST burst 3.1 s before firsttick, FALLBACK 9.8 s
before the detected loss, no EXEC events.

## Verdict

**MEASURED** first device loss: `DXGI_ERROR_INVALID_CALL (0x887A0001)`; watch log
`DEVLOST t_ms=... reason=0x887a0001`. **MEASURED** last GPU-relevant events: substitute-PSO
creation at init, a D4a committed fallback ~10 s before loss, and fence signals. This is enough
to reject a GPU hang/TDR (`HUNG/RESET`) as the reported reason, but **not enough to name the root**:
the ring contains no submit through our wrapper, so neither VA-mismatch nor garbage compute can be
causally attributed yet. No H3 fix is written; no flag is promoted. The next measurement must
name the PC call that first observes the already-lost device (or a direct D3D12Core-side fault)
before selecting H3.1 vs H3.2.
