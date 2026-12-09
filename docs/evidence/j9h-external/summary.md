# J9h external research pack — claims + local verdicts (2026-12-09)

Source: external research answer relayed by the owner (mediated mode; every outbound
pack must carry repo/source links or the external side does not browse). Footnote URLs
in the forwarded text did not survive relay ([[208]] style markers only) — treat all
claims below as REPORTED until a local command confirms them. Repos referenced:
https://github.com/jeffreyfortnight/bridge_core_code (ours),
https://github.com/larpcity/larpcity-neo (reference, read-only contracts only).

## Claims to test locally

Q1 device loss 0x887A0001:
- Public measured case (VIctory #3795, via search snippets): CreateShaderResourceView
  with invalid format cast (R9G9B9E5_SHAREDEXP SRV on R32_UINT texture) removes the
  device with INVALID_CALL on a real driver without debug layer. Void view creates
  escalate invalid desc -> device removal instead of an HRESULT.
- Null-resource views still validate Format/ViewDimension on the driver.
- Main unchecked suspect named: DSV(21) console-vs-PC desc layout.
- Local tests: VIEWANOM checker (SRV/RTV/DSV dim/mip/format-compat vs resource
  GetDesc), runs j9g-view*. Null-SRV skip A/B already refuted as remover (nsrv1).

Q2 heap-from-file-mapping exhaustion:
- Claim: each open wraps the entire region; leak/commit growth per open on the
  FileMapping path (third-party measured reports). Our J9g one-heap-per-section
  reuse already avoids repeated opens; alternative MapView+FromAddress noted.

Q3 checker G semantics:
- Claim: clamps are pool reservation [base, base+size); slot-133 epilogue gate is
  likely a VA-equality check (GetGPUVirtualAddress == requested VA). Local test:
  MARKDR re-arm sampling remaining false objects (their slot-133 eax/out already
  change the picture: first false family now S_OK).

Q4 watchdog:
- Claim: larp disables the title watchdog via a per-build quit flag byte set every
  500 ms (not a code patch), and feeds the heartbeat during PSO-compile waits;
  external measured failure mode is an unsignalled inter-queue fence barrier.
  Local relevance: only after the device-loss wall; stall cause still UNKNOWN.

Q5 placeholder remap:
- Documented: MEM_REPLACE_PLACEHOLDER and coalesce require exact base+size match;
  UnmapViewOfFileEx requires the exact MapViewOfFile base. Suggested robust
  sequence: VirtualQuery state split -> unmap only at view base -> VirtualFree
  split for placeholder pages -> rebuild single-page placeholder on split failure
  -> MapViewOfFile3 replace. Local test: scatter trace-on capture of a failing run
  (phys_map ensure path), compare against probe placeholder_probe2 sequences.

Q6 descriptor model:
- Reference larp-gpu descriptor.rs confirms console increments 32/16/128 and that
  titles copy/read descriptors as data (RDNA2 V#), hence PC-encoded UAV descriptors
  break readback and UAV forwarding is skipped (our J8). No local action.

## Local verdicts so far

- Null-resource SRV skip: REFUTED as sole remover (j9g-nsrv1 same wall/timing),
  although offline probes measure instant removal for null SRVs with depth
  formats {40,45,55,118,119,120,121} TEXTURE2D (tools/scratch/q1_probes.rs).
- SRV dimension/mip anomalies: none with header-correct offsets (j9g-srv3).
- RTV/DSV anomalies: zero (per-kind counters, j9g-view3/4); SRV only the
  NumElements=0 buffer class, whose skip A/B is unchanged (j9h-buf0-*).
- Placed OptimizedClearValue drop A/B: unchanged (j9h-clr1/2).
- Descriptor-heap capacity: VIEWCAP audit clean — every view dest inside a
  recorded console heap range (j9h-cap4).
- Direct resource calls (RESFR ring): clean at the flip (j9h-resw1/3).
- Pack #2/#3 probe bugs: HeapDesc missing Alignment explained CreateHeap
  E_INVALIDARG; heap-start hidden RDX out-param confirmed by disasm bytes.
  The cast2 SRV-on-resource removal persists after both fixes (probe artifact
  still unexplained; in-game SRV-on-resource works thousands of times).
- Array-slice bounds (SRV/RTV/DSV first+count vs resource depth): clean (j9h-arr2).
- Descriptor-heap capacity (VIEWCAP audit vs recorded console heaps): clean (j9h-cap4).
- Pack #3 probe verdicts (offline, MEASURED): null depth-format SRVs and
  format-cast-mismatched SRVs remove the device instantly; R32_FLOAT SRV on
  32-bit depth resources (39/40) is safe; DSV depth views safe; swizzle
  committed combos fail synchronously. In-game depth-SRV gate (RTC_DEV_DEPTH_SRV,
  prod default ON) translates to R32_FLOAT on 39/40 resources and skips other
  depth SRVs + nulls; not yet verdict-clean (low-commit machine variance).
- Watchdog globals (static, this build): heartbeat IMG+0x71b6338, quit byte
  IMG+0x71b6340, kill callback IMG+0x71b6348; trap sites 0x2215c35/0x2215da9.
- Marker placements section-vs-committed redirect (engaged, MARKREDIR x16):
  REFUTED (j9h-m2d1 same wall). Texture offset alignment rounding (engaged,
  ALIGNMIS->0): REFUTED (j9h-taln1/2). Committed layout strip: REFUTED
  (j9h-clu1/2). GetDevice acquisition on wrapped children: ZERO calls
  (j9h-gdobj1/2). SIG-nofwd: invalid discriminator (title stalls pre-phase).
- Pending: flip cause (post-placement, SIG gap ~2.9 s); watchdog stall cause.
  Elevated ETW capture script filed at docs/evidence/j9h-etw1/run_capture.ps1
  (agent shell is not elevated).
