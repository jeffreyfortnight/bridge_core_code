# External research pack #3 (J9h, 2026-12-09) — mediation via owner

MUST follow links: our repo https://github.com/jeffreyfortnight/bridge_core_code
(docs/STATUS.md, SKILL.md, docs/evidence/j9g-*, docs/evidence/j9h-*,
pack #1 summary: docs/evidence/j9h-external/summary.md,
offline probe source: tools/scratch/q1_probes.rs).
Reference: https://github.com/larpcity/larpcity-neo and GPU mirror
https://git.gano.duckdns.org/gano/larp.
Microsoft docs on learn.microsoft.com: VirtualAlloc2, MapViewOfFile3,
GetCPUDescriptorHandleForHeapStart, ID3D12DescriptorHeap, CreatePlacedResource,
CreateCommittedResource, D3D12_HEAP_DESC, GetDeviceRemovedReason (search by API name).
SDK headers locally mirrored in our repo history references: Windows Kits 10.0.22621.0 um/d3d12.h.

Requirement: deep research with sources; separate MEASURED / documented / hypothesis;
one falsifiable local experiment per question.

## Update since pack #2 (all measured locally)

Refuted as the 0x887A0001 remover (in-game A/B, same wall/timing):
null-resource SRV forwarding (skip), BUFFER SRV NumElements=0 (skip),
placed OptimizedClearValue (drop), SRV/RTV/DSV desc anomalies
(dim/mip/format-compat checker, header-correct offsets, per-kind counters:
RTV/DSV zero anomalies), descriptor-heap capacity overflow (VIEWCAP audit:
every view dest handle inside a recorded console heap range),
direct resource calls (RESFR ring clean at flip), debug layer (dies ~2.5 s,
marker phase unreachable). Checker-A slot-133 samples: 9/9 S_OK with out written.

Offline probe results (tools/scratch/q1_probes.rs, real PC driver, no game):
- Heap slot 9 ABI confirmed: bytes `mov rax,[rcx+0xe0]; mov [rdx],rax; mov rax,rdx; ret`
  (hidden out-param in RDX; pack #2 Q2 solved).
- Null-resource SRV with depth formats {40,45,55,118,119,120,121} TEXTURE2D removes
  the device instantly; non-depth formats fine. (But in-game skip-all-nulls A/B
  above changed nothing — a second remover in the same phase must exist, or the
  in-game nulls are not the flip call.)
- Committed swizzle/cross-adapter combos: synchronous E_INVALIDARG at create.
- Descriptor-heap OOB write (slot 8 of 8): process AV crash, not graceful removal.
- SRV on a committed resource removes the device for EVERY format pair incl.
  identical formats, while CBV and RTV on equivalent resources succeed and the
  same SRV shape works thousands of times in-game. Probe artifact suspected;
  code in tools/scratch/q1_probes.rs starting at fn cast2 / fn committed.
- CreateHeap (slot 28) returns E_INVALIDARG for every tried D3D12_HEAP_DESC
  variant (props masks 0/1, flags 0/8/16, 64 MiB) in the same probe.

Flip timing (frozen ring, 1 ms poll): lands after slot-133 placements, during
title-internal work; exec/submit ring empty; last recorded calls are
slot-133 + SRV pairs and a GetDesc burst.

## Q1'''. What else in the marker phase can flip INVALID_CALL deferred?

Remaining candidates: (1) committed-fallback creates whose desc keeps console
layout 2/3 (64KB swizzle) — in-game they succeed (1199 in one trace run) whereas
the offline probe's committed swizzle cases failed synchronously; difference is
heap properties masks ([1,0,0,0,0] in-game vs [1,0,0,1,1] probe) — can a
swizzle-layout committed resource remove the device later, at first view/use?
(2) slot-133 placements on the reused section heap where section offset comes
from a newest-first mapping table that can alias (same offset for distinct VAs
was measured; aliasing may be intentional console physical-page aliasing).
(3) calls not in the device ring: fence Signal translations, DStorage/XMem
callbacks, or direct driver calls via an unwrapped device interface.
Research: which of these are documented/measured to produce deferred
0x887A0001 on NVIDIA D3D12; one falsifiable probe per candidate.

## Q2''. Probe SRV-on-resource artifact — spot the bug

Read tools/scratch/q1_probes.rs (fn cast2, fn committed, fn make_heap).
In-game identical-shaped calls succeed thousands of times. What in the probe's
SRV call (desc fields, heap creation flags/node mask, resource creation props,
handle arithmetic) differs from a known-good minimal D3D12 SRV example?
Also: why does CreateHeap return E_INVALIDARG for all tried D3D12_HEAP_DESC
variants — what field/requirement is missing (compare SDK D3D12_HEAP_DESC in
Windows Kits 10.0.22621.0 um/d3d12.h)?

## Q3''. Watchdog quit-flag location for a different title build

Pack #2 gave the mechanism for build 1.0.2.1 (BLAKE3 prefix b99f876b74d4a77f;
trap bytes c7 04 25 00 00 00 00 21 d4 8b 4d at RVA 0x23cf683; quit flag near
heartbeat 0x71b6338). Our image is a different build (sha256 begins e95020b2;
watchdog trap observed at IMG+0x2215c35: `mov rax,[rip+global]; test rax,rax;
je trap; call rax; mov dword [0],0`). Questions:
1. Generic method to locate heartbeat + quit globals from the trap site alone
   (which xrefs/fields to follow; is the quit flag always adjacent to heartbeat)?
2. In larp's run.rs, what exactly resets the quit flag during title startup and
   why does feeding every 500 ms win — is the flag a byte or a wider store?
Sources: larpcity-neo / larp mirror files named in pack #2 answer
(larp-loader/src/hooks.rs, apps/larp/src/run.rs), plus disassembly reasoning
from the trap snippet above.

## Q4''. (carry-over, still open) Scatter placeholder split step

From pack #2 Q5: canonical sequence uses VirtualFree(MEM_RELEASE|MEM_PRESERVE_PLACEHOLDER)
to split a placeholder and UnmapViewOfFileEx only at exact view base. Our
ensure path tries UnmapViewOfFileEx whole-view preserve first, then copy-remap.
Precisely which canonical step corresponds to our failing interior-page case,
and what does the canonical sequence do for the LAST page of a placeholder
(split refusal) — rebuild single-page placeholder, or is there a documented
coalesce-first sequence? One gle-logged offline matrix settling the order.
