# External research pack #2 (J9h, 2026-12-09) — mediation via owner

MUST follow links: our repo https://github.com/jeffreyfortnight/bridge_core_code
(status: docs/STATUS.md, evidence: docs/evidence/j9g-*, docs/evidence/j9h-*,
external pack #1 summary: docs/evidence/j9h-external/summary.md).
Reference repo: https://github.com/larpcity/larpcity-neo and its GPU crate mirror
https://git.gano.duckdns.org/gano/larp (per pack #1 answer).
Microsoft docs to consult: https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualalloc2
(placeholder exact-match semantics), https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-mapviewoffile3,
https://learn.microsoft.com/en-us/windows/win32/api/d3d12/nf-d3d12-id3d12descriptorheap-getcpudescriptorhandleforheapstart
(if the slug differs, search the API name on learn.microsoft.com),
https://docs.xbox.com (search CreatePlacedResourceX1; page may be NDA-gated),
Raymond Chen's placeholder series on devblogs.microsoft.com ("placeholder" VirtualAlloc2).

Requirement: deep research with sources; separate MEASURED / documented / hypothesis;
one falsifiable local experiment per question. Repo claims are labelled in our STATUS
with truth labels — keep the same discipline.

## Update since pack #1 (measured locally, all repeatable)

- Null-resource SRV skip A/B: same wall, same timing (refuted as remover).
- BUFFER SRV NumElements=0 skip A/B: same wall (refuted).
- View-desc anomaly checker (SRV/RTV/DSV dim, mip, DXGI-typeless format compat vs
  resource GetDesc, header-correct offsets): RTV/DSV zero anomalies; SRV only the
  NumElements=0 buffer class above.
- Direct resource/heap calls recorded via wrapper ring (RESFR): clean at the flip
  (GetDesc burst + two Map calls returning DEVICE_REMOVED after the flip).
- Debug layer (mode 1 and 2) dies at ~2.5 s, before the marker phase — dead instrument here.
- Checker-A epilogue samples (in-process DR0, 9 samples): slot 133 returns S_OK and
  writes the out pointer for every sampled object. ~4 objects per run still fail the
  checker via other paths (int3 guard lines 28 incl. multi-handler duplicates).
- Frozen PC-call ring (freeze on first removal flip, 1 ms poll): flip lands after
  slot-133 placements, during title-internal work; exec/submit ring stays empty.

## Q1'. What flips INVALID_CALL with no device-vtable entry in the ring?

Candidates not yet excluded: (a) slot-133 placements with OptimizedClearValue
(clear formats captured: 10, 28, and float-pattern values; PC create returns S_OK
synchronously — can a bad clear value remove the device lazily/deferred?);
(b) committed-fallback creates (1199 in one trace run) with translated descs
(layout forced to 64KB_STANDARD_SWIZZLE when heap is cross-adapter);
(c) descriptor-heap handle overflow: title creates 8000+ views; if its heap
NumDescriptors accounting (console increments 32/16/128) exceeds the PC heap
capacity we forwarded, writes past the heap end — does the NVIDIA driver remove
the device on view creation past heap capacity, and at what boundary?
(d) fence Signal/Wait translations (mirror clamp prod default) — SIG events look sane.
Research: which of these are documented/measured to produce deferred 0x887A0001
on NVIDIA D3D12, and one offline probe design per candidate (device+heap+views only).

## Q2'. Why does calling GetCPUDescriptorHandleForHeapStart crash from bare FFI?

Offline Rust probe (device+descriptor heap creation succeed, AddRef on the heap
works): calling heap vtable slots 8 (GetDesc), 9 (GetCPUDescriptorHandleForHeapStart),
10 (GetGPUDescriptorHandleForHeapStart) as fn(this)->usize all AV inside the callee;
sret-style call fn(out, this) at slot 9 returns without writing (out stays zero).
SDK header order: IUnknown 0-2, ID3D12Object 3-6, ID3D12DeviceChild::GetDevice 7,
ID3D12Pageable (no methods), GetDesc 8, GetCPUDescriptorHandleForHeapStart 9,
GetGPUDescriptorHandleForHeapStart 10 (d3d12.h in Windows Kits 10.0.22621.0).
Questions: XFG (DECLSPEC_XFGVIRT) indirect-call hash requirements for D3D12Core
layered objects? Does GetDesc's 16-byte by-value return (sret) poison adjacent
slot assumptions? How do public Rust/C samples call GetCPUDescriptorHandleForHeapStart
correctly — exact signature and any heap-flag prerequisites (SHADER_VISIBLE)?
Sources: learn.microsoft.com API page above, d3d12.h vtable sections, any public
Rust windows-rs examples.

## Q3'. Placed-resource GPU VA vs requested VA (checker gate hypothesis)

Pack #1 hypothesized the checker-A post-create gate (IMG+0x4e9b660) compares
GetGPUVirtualAddress() with the requested VA. Local fact: on a file-mapping heap,
PC assigns its own GPU VA; equality with the title VA cannot hold generally, yet
most checker-A calls pass the gate (only ~4 objects/run fail). Questions:
1. How does larp-neo/larp-gpu handle console GPU VA for placed resources on PC
   (search their virtmem/heap code at the links above): do they map host heaps so
   GPU VA == console VA, or translate at barrier/submit level?
2. What else could the gate at 0x4e9b660 check with ecx = create HRESULT
   (e.g. a generic HRESULT-to-bool-or-log helper)?

## Q4'. Watchdog quit-flag mechanics (for after the device-loss wall)

Pack #1 reported larp sets a per-build watchdog-quit flag byte every 500 ms
(watchdog_quit_flag(base, hash) in apps/larp/src/run.rs) and feeds the heartbeat
during PSO waits. Questions: how is the flag located per build (pattern scan?
hash of image? exported symbol?), what writes does the title itself do to the flag
at startup (why re-set every 500 ms), and where is feed_watchdog_at called from
(exact wait sites)? Link the exact files/lines in larpcity-neo or the larp mirror.

## Q5'. Scatter placeholder split: which exact call fails with 487?

Our ensure path (phys_map): UnmapViewOfFileEx(whole view, RELEASE_PRESERVE_PLACEHOLDER)
at view base works; at allocation base fails 487 when merged; interior committed
pages that cannot be split fall back to copy-remap. Failures now occur in ~1/3 of
runs within the first seconds (title int3 IMG+0xf2cc4b on a zero return).
Against the documented exact-match semantics (VirtualAlloc2/MapViewOfFile3 docs
linked above; Raymond Chen placeholder posts): which step in the canonical
split-then-replace sequence corresponds to our failing call, and does the canonical
sequence use VirtualFree(MEM_RELEASE|MEM_PRESERVE_PLACEHOLDER) split instead of
UnmapViewOfFileEx for the interior-page case? One offline probe matrix design
(placeholder region + view + split attempts, gle logged per call) to settle order.
