# Deep-research questions for Qwen (external review)

You have read-only access to this repository (bridge_core_2): a clean-room Rust layer that
translates a console (Xbox Series X / Anaconda) D3D12 / XMem / APU ABI to PC for a read-only game
image (`game_scarlett_master.exe`). Read `docs/STATUS.md` and `AGENTS.md` first. Every claim in the
repo is labelled MEASURED / REPORTED / HYPOTHESIS. We need DEEP, CONTRACT-LEVEL answers grounded in
the local GDKX headers (`d3d12_xs.h`, `xmem.h`, `apu.h`, `xdspaudio.h`), not guesses. Where you
propose code, give exact structs/signatures and cite the GDKX header + interface.

## Q1 — Current wall: NULL descriptor at IMG+0x6eb888 (highest priority)
MEASURED chain: `IMG+0x6eb740` (`test rcx,rcx; je int3`) gets rcx=NULL from `IMG+0x6ebaa0`, which
returns NULL via `test al,al; je` after calling `IMG+0x320090` — a DESCRIPTOR-PACK function
(`mov [rcx+8],edx; and..; or..; mov [rcx+0xc],dx; ...`) that returns eax=0. So the title's
descriptor allocator produced offset 0 (NULL). The descriptor heap is created via DEVICE slot 0x85
`OpenExistingHeapFromAddress` (NOT slot 14 CreateDescriptorHeap). Questions:
- What is the exact GDKX `D3D12_DESCRIPTOR_HEAP_DESC` / console descriptor-heap layout, and does the
  console `OpenExistingHeapFromAddress` (slot 0x85) descriptor heap size/increment differ from PC?
- Why would the descriptor-pack (0x320090) return 0 — heap exhausted, increment 0, or a wrong size
  passed in the 0x85 translation? Give the exact contract and the minimal correct translation.
- Provide a concrete code fix (Rust, std-only) for the 0x85 descriptor-heap path.

## Q2 — 0x85 CreatePlacedResourceX desc flags
MEASURED: we translate `desc flags 0x300000 -> 0x10` (drop 0x300000, heap flags 0x421). What are
console flags 0x300000 per GDKX (`D3D12XBOX_RESOURCE_PLACEMENT`/allocation flags)? Is dropping them
correct, or do they change the resource layout/size (which would make the descriptor arithmetic
wrong)? Give the exact flag meanings and correct handling.

## Q3 — PSO cache (RDNA2 microcode) vs DXIL recompile
MEASURED: the title loads a PSO cache (`D3D12XBOX_DESERIALIZE_GRAPHICS_PIPELINE_STATE` = packet +
per-shader zlib-compressed GFX10 microcode) and calls device slot 0x39
`DeserializeGraphicsPipelineStateX`; we return E_NOTIMPL (title falls back). GDKX `d3d12_xs.h`:
- Is there a documented path for the title to RECOMPILE PSOs from DXIL (`shaders.rpf`) instead of the
  cache? Which device method (slot 60 `CreateGraphicsPipelineStateX`? CreateComputePipelineStateX?)
  and what desc?
- Is the E_NOTIMPL fallback (to a creation method) contractually safe, or does the title require the
  cache? Cite GDKX.
- If a translation is required, what is the minimal viable approach (DXIL reuse vs GFX10 translate)?

## Q4 — Descriptor heap GetDesc (slot 8) and GetDescriptorHandleIncrementSize (slot 0xf)
MEASURED: forwarding 0xf to the PC device (RTC_DEV_SLOT15_FWD) did NOT change the crash. The console
descriptor-heap `GetDesc` (slot 8) layout — does it differ from PC `D3D12_DESCRIPTOR_HEAP_DESC`?
Give the GDKX console struct and the correct GetDesc translation (we currently forward/log).

## Q5 — Frame clock (slot 80 WaitFrameEventX)
MEASURED: we aligned the token to a consecutive frame count (larp contract). Is the token/timeout
semantics correct per GDKX `WaitFrameEventX`? Give the exact contract (token meaning, timeout,
event kinds) so we can be sure the cadence is right.

## Q6 — Synthesis
Given all the above and the repo, what is the SINGLE most likely root of the 0x6eb888 NULL
descriptor, and the smallest correct change (with GDKX contract + code) to move the image past its
first frame? Rank the top 3 candidate fixes by likelihood and give the exact code for #1.

Return your answer with code blocks. Do not modify the repo.