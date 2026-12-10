# J5 — DRED instrument verdict (2026-12-09) + direct-call leak audit

Question: find the first fault behind `DXGI_ERROR_INVALID_CALL (0x887A0001)`
with zero forwarded submits (J3a). Instrument: DRED auto-breadcrumbs +
page-fault dump (`-DiagDevWatch -DiagDred`, S6), cold `trace_try` at DEVLOST
(poller retries x5) and at the VEH wall.

## Verdict: DRED unavailable on this runtime/driver — instrument inconclusive

- Offline probe (retired by the S6 scratch policy; source in git history before commit S6,
  System32 d3d12.dll 26100.9818,
  fresh device): QI `ID3D12DeviceRemovedExtendedDataSettings` and `...Settings1`
  both `0x80004002 E_NOINTERFACE`; QI `...ExtendedData` succeeds but
  `GetAutoBreadcrumbsOutput` on a healthy device = `0x887A0004`.
- In-game (j5-dred1..4): settings QI `E_NOINTERFACE` (enable skipped);
  crumbs/pagefault `0x887A0004 NOT_CURRENTLY_AVAILABLE` at the VEH wall dump
  and across all poller retries after DEVLOST. Breadcrumb data is simply not
  recorded when enablement cannot be forced on this driver.
- Agility runtime does not rescue this: selection needs `D3D12SDKVersion`
  exported by the title exe + a `D3D12\` folder beside it; the target image
  is read-only (AGENTS §1). Revisit only if the owner's copy layout changes.

## Direct-call leak hypotheses — refuted

- GetDevice leak: title never calls slot 0x7 (GetDevice) on wrapped objects
  (j5-getdev1 raw typed log, 28.6 MB: 0 `OBJ * slot=0x7` lines, 0 `GetDevice`
  lines, while 1528 OBJ lines exist).
- QI leak: DevWrap QI returns the wrapper for accepted IIDs (real object only
  for `IID_IDXGI_DEVICE`); objwrap QI returns the wrapper itself.
- Real queue leak: both CreateCommandQueue paths wrap; the only PC
  `ExecuteCommandLists` call site in our code is the wrapped slot 0x0a
  forwarder (exec_ring empty stands).
- J1 reproduced on the current stack (j5-pcring1, `-DiagPcRing -DiagDevWatch`):
  last forwarded calls before DEVLOST are the DEV(0x12)/DEV(0x13) view-create
  flood at the loss millisecond, then one DEV(0x85); create ring shows the
  repeating slot-133 texture creates ending ~1.2 s before the loss. No new
  forwarded culprit.
- `nvlddmkm` Event 153 correlation refuted: 5 events at 04:03–04:05 today
  (a prior session's window); zero events during this session's 12 runs
  (04:59–05:25).

## Endpoint variance note

j5-dred2/dred3 landed on the intermittent `IMG+0x14a6390` family (12 hits,
survival ~13 s) instead of `IMG+0x2474606`; j5-dred1/dred4/getdev1/pcring1
on `0x2474606`. Guards (the 11) stayed 0 in all runs.

## Next

Root cause of `0x887A0001` remains UNKNOWN. Remaining instrument options,
in order: (1) HRESULT-capturing create ring on every forwarded override
(extension of pc_ring entries with ret codes — finds the last failing
forwarded create before the loss, if any); (2) debug-layer A/B re-run on the
current (trace-gated) stack to check whether the I1 endpoint shift persists.
Do not re-run DRED on this runtime.
