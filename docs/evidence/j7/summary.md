# J7 — debug-layer A/B re-run on the trace-gated stack (2026-12-09)

Run: `bounded_run.ps1 -Tag j7-infoq1 -InfoQ -DiagDevWatch` (RTC_D3D12_DEBUG=2,
info-queue drain in the devwatch poller), free commit 22.75 GiB.

Result: endpoint moved again — wall `IMG+0x247af2d`, exit=2173 (0x87d),
survival 3656 ms, fatal=4, guards (the 11) all 0, no DEVLOST/INFOQ verdict
lines before the span-assert death.

Verdict: I1 reproduced on the S3+ stack. The debug layer still perturbs and
moves the endpoint, so INFOQ ERROR texts from a debug-layer run must NOT be
named as the cause of the `0x887A0001` loss on the unperturbed stack. The
debug layer remains a diagnostic for *other* questions only.
