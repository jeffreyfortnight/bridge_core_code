# External research questions (J9h, 2026-12-09)

Context for any question: bridge_core_2 is a local Rust compatibility layer that runs a
read-only Xbox Series X image (game_scarlett_master.exe) on a PC D3D12 runtime via IAT hooks
and COM wrapper vtables. Repo (if accessible): https://github.com/jeffreyfortnight/bridge_core_code
Reference project (read-only research source): https://github.com/larpcity/larpcity-neo
Key local docs in repo: docs/STATUS.md, SKILL.md, docs/HISTORY.md, docs/evidence/j9g-*/.

General requirement: deep research with sources (Microsoft docs/headers, driver known issues,
public reverse-engineering writeups). Separate MEASURED fact / documented behavior / hypothesis.
For each answer, propose one falsifiable local experiment that settles it.

## Q1 (main wall): which forwarded view create removes the device with 0x887A0001?

Measured sequence in-game (repeatable): the title creates ~3800 placed resources via console
slot 133 CreatePlacedResourceX1 on a PC file-mapping heap (OpenExistingHeapFromFileMapping,
one heap per section, reused), interleaved with SRV creates (slot 18). Then a burst of view
creates: ~1200 UAV (slot 19, we do NOT forward these since J8), ~500 RTV (slot 20, forwarded
verbatim), ~40-1000 DSV (slot 21, forwarded verbatim). GetDeviceRemovedReason flips to
0x887A0001 (DXGI_ERROR_INVALID_CALL) somewhere in/just after this phase; no submits occur
(exec ring empty). Frozen-ring capture (ring freezes on the flip, 1 ms poll) shows the flip
landing right after slot-133 placements / SRV creates, not provably on a specific call.

Refuted already by local A/B: skipping null-resource SRV forwarding changes nothing (same
wall, same timing); SRV dimension/mip-slice vs resource GetDesc are all consistent
(header-verified offsets); console and PC enum numbering for RESOURCE/SRV/UAV/RTV dimensions
is identical; console RTV desc layout equals PC layout.

Questions:
1. On the NVIDIA D3D12 driver (inbox WDDM, Windows 11), which Create*View calls can set the
   device-removed reason to INVALID_CALL instead of returning an error, given the calls return
   void? Known triggers: format/dimension incompatibility, mip-slice out of range,
   resource format not viewable with the requested view format (beyond typeless rules),
   viewing a resource created with VIDEO_ENCODE / cross-adapter flags, debug-layer-only vs
   runtime-driver checks.
2. Specific formats in play: resources are TEXTURE2D/TEXTURE3D with DXGI formats 42
   (R32_UINT), 26 (R11G11B10_FLOAT), 28 (R8G8B8A8_UNORM), 10 (R16G16B16A16_FLOAT), 2/3/4
   (R32G32B32A32 family), 87 (B8G8R8A8_UNORM). Are R11G11B10_FLOAT and R32_UINT valid SRV/RTV
   formats on NVIDIA? Any restrictions (e.g. R11G11B10_FLOAT not renderable -> RTV creation
   removes device)?
3. Null-resource views: PC allows CreateShaderResourceView(nullptr, desc, handle) producing a
   null descriptor. We captured null SRVs with formats 120/119/115/86 (dim TEXTURE2D) right at
   the flip ms, but skipping all null SRVs changed nothing. Is there any null-view combination
   (format/dimension) that the NVIDIA driver treats as INVALID_CALL? What does the driver
   actually validate for null-resource views?
4. Descriptor completeness: could a forwarded view create remove the device if the target
   descriptor heap handle is valid but the heap itself was created with console-side flags
   translated verbatim (heap created via forwarded CreateDescriptorHeap)?

Experiments to propose: minimal offline probes (create device+heap, call the suspect creates,
poll GetDeviceRemovedReason) per candidate.

## Q2: OpenExistingHeapFromFileMapping exhaustion

Measured: opening a fresh PC heap from the same file mapping on every call succeeded 125
times, then every call returned E_OUTOFMEMORY (0x8007000e) deterministically; all 246 failing
calls were in one title phase. One heap per section, reused, fixed it (thousands of placements
then succeed). Questions:
1. Is there a documented or known undocumented per-file-mapping / per-device heap-object limit
   in the NVIDIA D3D12 driver around ~125-128 concurrent heaps derived from one mapping?
   Does E_OUTOFMEMORY from OpenExistingHeapFromFileMapping correlate with live heap count,
   total committed heap bytes, or handle count?
2. Are heaps opened from file mappings unusually expensive (driver reserves GPU VA window per
   heap)? Any known alternative: OpenExistingHeapFromAddress on the mapping base (we use
   file-mapping opens because placements live in section views at arbitrary offsets).

## Q3: title-internal checker semantics (disassembly provided)

Function G at IMG+0x131a270 (title): reads word[obj+0x10]&0x1f80; values 0x980 -> checker A
(IMG+0x193de10), others -> checker B (IMG+0x6dc20 via thunk). A epilogue calls device vtable
slot 133 CreatePlacedResourceX1(this, VA, desc*, layout, clear*, riid, out=&obj+0x240) and
returns true iff that HRESULT >= 0 (then a follow-up call at IMG+0x4e9b660 gates the result).
The VA argument is clamped: r15 = aux+0x10 (a pool VA), r8 = global G1, rdx = r15 if r8>=r15
or [G2]+r8<=r15 else r15-r8+[G3]. Questions:
1. What are G1/G2/G3 likely to be from this arithmetic (pool window base/size globals)?
2. What does the follow-up call (IMG+0x4e9b660, arg ecx = the create HRESULT) likely check?
3. Checker B (IMG+0x6dc20): computes sizes from word[obj+0xc]&0xfff * dword[obj+8], alignment
   rounding when word[obj+0xe] bits 0..2 set, then a long descriptor build. What subsystem is
   this likely to be (texture computer? placement allocator?) and what does its false return
   mean for the later commit dispatch at IMG+0x501f530, which dereferences [entry+0x20]?

## Q4: title hang watchdog and main-loop stall

Reference documentation (larpcity larp troubleshooting) states IMG+0x2215c35 is the title's
30-second hang watchdog firing because the main loop stalled, and larp exposes
LARP_TITLE_WATCHDOG=0 to disable it. In our runs the watchdog fired once at ~49 s survival
after the marker pass (main loop appears stalled; no submits through our wrapped queue).
Questions:
1. How does larp implement LARP_TITLE_WATCHDOG=0 technically (which patch/hook site, searched
   in their public repo)? Is the watchdog thread/callback the same mechanism (global callback
   at IMG+0x71BC348 called from IMG+0x2215c27, null -> deliberate store-to-zero crash at
   IMG+0x2215c35)?
2. After a resource-commit pass, what does this title's main loop most likely wait on
   (frame fence, present, PSO compile completion, DStorage callbacks)? Which of our known
   translations (frame pacing via Sleep/WaitFrameEventX, fence mirroring, PSO substitute)
   could leave it waiting forever, and how would larp's equivalents differ?

## Q5: scatter placeholder remap intermittence

Measured: MapViewOfFile3 placeholder split/remap of 64 KiB windows inside a multi-GB
placeholder region fails intermittently (~1/3 of runs, address-layout dependent) with
ERROR_INVALID_ADDRESS (487) on UnmapViewOfFileEx(RELEASE_PRESERVE_PLACEHOLDER) at the
allocation base; calling it at the exact view base works; interior committed pages that
cannot be split are handled by copy-remap fallback. Offline probes (placeholder_probe2)
verified correct sequences. Questions:
1. Known Windows pitfalls: when does UnmapViewOfFileEx with RELEASE_PRESERVE_PLACEHOLDER
   return 487 despite the address being a view base (merged VADs, sub-allocation views,
   placeholder ranges created by VirtualAlloc2 with specific flags)?
2. What is the most robust primitive sequence to replace one 64 KiB page inside a placeholder
   region with a mapping of an arbitrary section at an offset, preserving the rest?
   (VirtualFree MEM_RELEASE + MapViewOfFile3 re-split? NtMapViewOfSection with
   SECTION_MAP_*? ReservePlaceholder + MapReplace?)

## Q6: general — running this title on PC graphics stacks

Any public documented experience (GDKX, larp, xvdd/esrea-class layers) on: console
CreatePlacedResourceX1 argument semantics vs PC CreatePlacedResource (BARRIER_LAYOUT vs
RESOURCE_STATES in arg 4), console descriptor increments (32/16/128) vs NVIDIA PC increments,
and descriptor readback expectations of console titles (why PC-encoded UAV descriptors crash
console title readback, forcing the skip-UAV workaround)?
