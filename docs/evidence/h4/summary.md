# H4 — docs sync; E1k NOT tagged (MEASURED)

`tools/verify.ps1` ALL PASS and `flag_lint: OK` in `verify.log`. STATUS, FLAGS, SKILL §5, ROADMAP
and `bounded_run.ps1` agree: `RTC_DIAG_DEV_WATCH` and `RTC_FENCE_MIRROR_MONOTONIC` are explicit
OFF by the runner, enabled only by `-DiagDevWatch` / `-FenceMonotonic`.

No HISTORY line was added: no wall closed in H1–H3. No E1k tag: H3 was deliberately not entered
because H1/H2 did not causally name the device-loss root.

Measured state: PC device loss is real and its reason is `DXGI_ERROR_INVALID_CALL (0x887A0001)`.
The fence `-1` branch and `ID3D12Resource::Map` returning `DEVICE_REMOVED` are downstream
symptoms. The first transition occurs ~24 s after firsttick; the compact GPU ring shows a
substitute-PSO burst before firsttick and a D4a committed fallback ~10 s before loss, but no
`EXEC` event through our queue wrapper. Root remains UNKNOWN; the next cycle must name the PC
call that first observes the lost device before choosing a gate.
