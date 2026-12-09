# External research pack #4 (J9h, 2026-12-09) — mediation via owner

MUST follow links: our repo https://github.com/jeffreyfortnight/bridge_core_code
(docs/STATUS.md, SKILL.md, docs/evidence/j9h-external/summary.md,
docs/evidence/j9h-*, offline probe: tools/scratch/q1_probes.rs).
Reference: https://github.com/larpcity/larpcity-neo and mirror
https://git.gano.duckdns.org/gano/larp.
Microsoft docs on learn.microsoft.com (search by API name): CreateShaderResourceView,
GetCPUDescriptorHandleForHeapStart, ID3D12CommandQueue::Signal,
D3D12_DESCRIPTOR_HEAP_DESC, CreateHeap, GetDeviceRemovedReason,
D3D12 ETW provider / WPR profiling fundamentals.

Requirement: deep research with sources; MEASURED / documented / hypothesis split;
one falsifiable local experiment per question.

## Update since pack #3 (measured locally)

- Probe fixes applied (HeapDesc Alignment field; cast2 diagnostic slot-8 loop
  removed; Shader4ComponentMapping restored to 0x1688; committed props masks 0/0):
  cast2 SRV-on-committed-resource STILL removes the device for every format pair
  including identical formats, while CBV (slot 17) and RTV (slot 20) on equivalent
  committed resources succeed and null-resource SRV works for non-depth formats.
  CreateHeap still E_INVALIDARG for all tried HeapDesc variants.
- In-game refutations added: array-slice bounds clean (arr_ok checker);
  RESFR 8192-entry window contains zero GetDevice (slot 7) calls while the
  GetDesc flood dominates; placed-clear drop and buffer-SRV0 skip unchanged.
- Flip timing (1 ms poll, ring frozen at flip): last fence Signal burst ends
  ~2.8-3.6 s before the flip in 5/5 measured runs; ring tail at flip is
  slot-133/SRV pairs or a GetDesc burst; exec/submit ring always empty.

## Q1''. Probe SRV-on-resource artifact — what is still wrong?

Read tools/scratch/q1_probes.rs fn cast2 + fn committed + fn make_heap in the repo.
Facts: device from D3D12CreateDevice(null, 0xC000); SRV heap ty=0 (CBV_SRV_UAV),
num=8, flags=1 (shader-visible, also tried 0), start handle via slot-9 out-param
(convention confirmed by disasm bytes); resource via CreateCommittedResource
props [1,0,0,0,0], heap_flags=0, desc TEXTURE2D 256x256 fmt=X flags=RT|0,
state COMMON, clear NULL; GetDesc on the resource returns sane dim/format;
SRV desc = [fmt, 4, 0x1688, 0, 1, 0, 0, 0] (Texture2D, MipLevels=1);
call slot 18 (this, res, desc, start) -> GetDeviceRemovedReason = 0x887A0001
immediately. CBV (slot 17, buffer resource, heap ty=1) and RTV (slot 20, heap
ty=2) succeed with the same shapes. In-game, the identical-shaped SRV call
through our forwarder succeeds thousands of times on section-heap and
committed-fallback resources. Questions:
1. What differs? (desc size/union extent the driver reads, heap flags, resource
   heap props node masks 0 vs 1, initial state, FL 12_0 vs in-game device creation
   path, layered-device method signatures for slot 18 specifically).
2. CreateHeap E_INVALIDARG persists with the 48-byte HeapDesc (alignment=0,
   flags 0/8/16, masks 0/1, 64 MiB and 2 MiB): which field/requirement is still
   wrong per SDK D3D12_HEAP_DESC in Windows Kits 10.0.22621.0 um/d3d12.h?
One minimal corrected probe snippet (cast2 fixed) is the deliverable.

## Q2''. Deferred removal ~3 s after last fence Signal

Measured: fence Signal bursts (via our queue wrapper, PC slot 14, hr logged by
title as success) stop ~2.8-3.6 s before GetDeviceRemovedReason flips to
0x887A0001, in 5/5 runs; no submits ever reach the wrapped queue
(ExecuteCommandLists2X returns E_NOTIMPL by design, refuted translation in B2).
Questions:
1. Which driver mechanisms delay INVALID_CALL detection by seconds after the
   causative call — deferred validation queues, fence-signal processing,
   page-table/completion timeouts? Is a ~3 s lag consistent with any documented
   D3D12Core/NVIDIA behavior (e.g. validation on next Signal processing)?
2. If the title obtained the REAL device (ID3D12DeviceChild::GetDevice on a
   resource/queue returns the real device; our queue wrapper forwards slot 7
   verbatim) and submits through it, how could a local layer detect/name those
   calls? Practical options: D3D12 ETW provider events (provider GUID, keywords,
   what fields name the invalid call), WPR/WPA workflow, or driver callbacks.
   Research the concrete ETW setup steps and event names.

## Q3''. Watchdog xref method — validate on our trap shape

Our trap (different build): at IMG+0x2215c27 `mov rax,[rip+0x4fa071a]`
(global callback ptr, IMG+0x71bc348), `test rax,rax; je +2`, `call rax`,
then at IMG+0x2215c35 `mov dword [0],0`. The callback is invoked then the trap
store executes regardless (callback presumably does not return normally).
Questions:
1. Is this callback the watchdog's kill action (registered crash handler) rather
   than the heartbeat-compare loop itself? Where would heartbeat/quit globals sit
   relative to this call site in the xref method from pack #2 (trap -> callers ->
   compare operand = heartbeat, loop-head branch operand = quit)?
2. For this shape, which xref set pinpoints heartbeat vs quit: writers of the
   callback global, readers of the trap function, or the loop that calls it?
   Give the concrete static-analysis recipe (capstone/pefile over the image,
   which patterns to scan) to extract both RVAs for our build.
Sources: larp hooks.rs/run.rs at the links above; disasm reasoning from the
trap snippet.

## Q4''. (carry-over) Placeholder split step for an interior page

Pack #2/#3 established: VirtualFree split for placeholder pages,
UnmapViewOfFileEx only at exact view base, rebuild single-page placeholder on
split refusal (not coalesce first). Our ensure path tries whole-view
UnmapViewOfFileEx(RELEASE_PRESERVE_PLACEHOLDER) first (works at view base,
487 at allocation base when merged), then copy-remap fallback; failures now
~1/3 of runs in the first seconds at the title int3 on our zero return.
Question: in the canonical sequence, at which exact step do we still differ for
an interior page that is currently a mapped view (not placeholder) — should the
sequence be VirtualFree-split on the placeholder remainder BEFORE unmapping the
view, or unmap-then-split, and what does VirtualQuery state transition look like
at each step (gle per call)? One gle-logged offline matrix settling the order.
References: learn.microsoft.com VirtualAlloc2/MapViewOfFile3 pages linked above;
Raymond Chen placeholder series on devblogs.microsoft.com.
