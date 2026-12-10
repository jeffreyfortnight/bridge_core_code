---
author: sdgmiller
title: "D3D12XBOX_SYNC_FLAGS (Xbox Series consoles)"
description: "Specifies flags that direct synchronization operations in several synchronization APIs."
kindex: D3D12XBOX_SYNC_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SYNC_FLAGS (Xbox Series consoles)  

Specifies flags that direct synchronization operations in [SyncTopOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md), [SyncBottomOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md), [Write32BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md), [Write64BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md), [Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md), and [WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SYNC_FLAGS  : UINT  
{  
    D3D12XBOX_SYNC_FLAG_NONE = 0x00000000,  
    D3D12XBOX_SYNC_FLAG_ICACHE_INVALIDATE = 0x00000001,  
    D3D12XBOX_SYNC_FLAG_ICACHE_RANGE = 0x00000002,  
    D3D12XBOX_SYNC_FLAG_ICACHE_MARGIN = 0x00000003,  
    D3D12XBOX_SYNC_FLAG_KCACHE_INVALIDATE = 0x00000080,  
    D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE = 0x00000100,  
    D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE = 0x00000020,  
    D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK = 0x00000010,  
    D3D12XBOX_SYNC_FLAG_GL0_INVALIDATE = D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE,  
    D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE = 0x00000200,  
    D3D12XBOX_SYNC_FLAG_GL1_RANGE = 0x00000008,  
    D3D12XBOX_SYNC_FLAG_GL1_MARGIN = 0x0000000C,  
    D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE = 0x00004000,  
    D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED = 0x00000400,  
    D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK = 0x00008000,  
    D3D12XBOX_SYNC_FLAG_GL2_VOLATILE = 0x00000800,  
    D3D12XBOX_SYNC_FLAG_GL2_RANGE = 0x00001000,  
    D3D12XBOX_SYNC_FLAG_GL2_MARGIN = 0x00001800,  
    D3D12XBOX_SYNC_FLAG_BASE_COHERENCY = 0x01000000,  
    D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_COHERENCY = 0x40000000,  
    D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_COHERENCY = 0x20000000,  
    D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_INVALIDATE = 0x02000000,  
    D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_INVALIDATE = 0x04000000,  
    D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_DATA_FLUSH = 0x00040000,  
    D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_DATA_FLUSH = 0x00080000,  
    D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_META_FLUSH = 0x08000000,  
    D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_META_FLUSH = 0x10000000,  
    D3D12XBOX_SYNC_FLAG_CS_PARTIAL_FLUSH = 0x00100000,  
    D3D12XBOX_SYNC_FLAG_VS_PARTIAL_FLUSH = 0x00200000,  
    D3D12XBOX_SYNC_FLAG_PS_PARTIAL_FLUSH = 0x00400000,  
    D3D12XBOX_SYNC_FLAG_STREAMOUT_FLUSH = 0x00800000,  
    D3D12XBOX_SYNC_FLAG_PFP_SYNC_ME = 0x00000040,  
    D3D12XBOX_SYNC_FLAG_SYNC_CPDMA = 0x00020000,  
    D3D12XBOX_SYNC_FLAG_IDLE = 0x80000000,  
    D3D12XBOX_SYNC_FLAG_TOP_MASK = D3D12XBOX_SYNC_FLAG_ICACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_ICACHE_RANGE | D3D12XBOX_SYNC_FLAG_ICACHE_MARGIN | D3D12XBOX_SYNC_FLAG_KCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL1_RANGE | D3D12XBOX_SYNC_FLAG_GL1_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL2_VOLATILE | D3D12XBOX_SYNC_FLAG_GL2_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_RANGE | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED | D3D12XBOX_SYNC_FLAG_BASE_COHERENCY | D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_COHERENCY | D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_COHERENCY | D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_INVALIDATE | D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_INVALIDATE | D3D12XBOX_SYNC_FLAG_PFP_SYNC_ME | D3D12XBOX_SYNC_FLAG_IDLE,  
    D3D12XBOX_SYNC_FLAG_BOP_MASK = D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL2_VOLATILE | D3D12XBOX_SYNC_FLAG_GL2_RANGE | D3D12XBOX_SYNC_FLAG_GL2_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED | D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_DATA_FLUSH | D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_DATA_FLUSH | D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_META_FLUSH | D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_META_FLUSH | D3D12XBOX_SYNC_FLAG_CS_PARTIAL_FLUSH | D3D12XBOX_SYNC_FLAG_VS_PARTIAL_FLUSH | D3D12XBOX_SYNC_FLAG_PS_PARTIAL_FLUSH | D3D12XBOX_SYNC_FLAG_STREAMOUT_FLUSH | D3D12XBOX_SYNC_FLAG_IDLE,  
    D3D12XBOX_SYNC_FLAG_TOP_COMPUTE_MASK = D3D12XBOX_SYNC_FLAG_ICACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_ICACHE_RANGE | D3D12XBOX_SYNC_FLAG_ICACHE_MARGIN | D3D12XBOX_SYNC_FLAG_KCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL1_RANGE | D3D12XBOX_SYNC_FLAG_GL1_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL2_VOLATILE | D3D12XBOX_SYNC_FLAG_GL2_RANGE | D3D12XBOX_SYNC_FLAG_GL2_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED | D3D12XBOX_SYNC_FLAG_IDLE,  
    D3D12XBOX_SYNC_FLAG_BOP_COMPUTE_MASK = D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE | D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE | D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK | D3D12XBOX_SYNC_FLAG_GL2_VOLATILE | D3D12XBOX_SYNC_FLAG_GL2_RANGE | D3D12XBOX_SYNC_FLAG_GL2_MARGIN | D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED | D3D12XBOX_SYNC_FLAG_CS_PARTIAL_FLUSH | D3D12XBOX_SYNC_FLAG_IDLE,  
} D3D12XBOX_SYNC_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SYNC_FLAG_NONE | No flags. |  
| D3D12XBOX_SYNC_FLAG_ICACHE_INVALIDATE | Invalidate cache lines in the shader instruction cache (all lines by default). ICACHE is the shader program cache. |  
| D3D12XBOX_SYNC_FLAG_ICACHE_RANGE | Only invalidate cache lines in the shader instruction cache that fall within the given range. ICACHE is the shader program cache. |  
| D3D12XBOX_SYNC_FLAG_ICACHE_MARGIN | Only invalidate the cache line in the shader instruction cache at the beginning of the given range and the cache line at the end of the given range (aka FIRST_LAST). ICACHE is the shader program cache. |  
| D3D12XBOX_SYNC_FLAG_KCACHE_INVALIDATE | Invalidate all cache lines in the shader's scalar constant cache. |  
| D3D12XBOX_SYNC_FLAG_VCACHE_INVALIDATE | Invalidate all cache lines in the shader's vector cache (aka GL0/TCP). |  
| D3D12XBOX_SYNC_FLAG_MCACHE_INVALIDATE | Invalidate all cache lines in the metadata cache. MCACHE is the cache of metadata for shader access of compressed color and depth/stencil resources. |  
| D3D12XBOX_SYNC_FLAG_MCACHE_WRITEBACK | Flush all cache lines in the metadata cache. MCACHE is the cache of metadata for shader access of compressed color and depth/stencil resources. |  
| D3D12XBOX_SYNC_FLAG_GL0_INVALIDATE | Invalidate all cache lines in the shader's vector cache (aka VCACHE/TCP). |  
| D3D12XBOX_SYNC_FLAG_GL1_INVALIDATE | Invalidate cache lines in the shader's level-1 cache (all lines by default). |  
| D3D12XBOX_SYNC_FLAG_GL1_RANGE | Only invalidate cache lines in the shader's level-1 cache that fall within the given range. |  
| D3D12XBOX_SYNC_FLAG_GL1_MARGIN | Only invalidate the cache line in the shader's level-1 cache at the beginning of the given range and the cache line at the end of the given range (aka FIRST_LAST). |  
| D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE | Invalidate cache lines in the shader's level-2 cache (all lines by default).  |  
| D3D12XBOX_SYNC_FLAG_GL2_INVALIDATE_UNSHARED | Only invalidate cache lines in the shader's level-2 cache that contain unshared data. |  
| D3D12XBOX_SYNC_FLAG_GL2_WRITEBACK | Flush cache lines in the shader's level-2 cache (all lines by default). |  
| D3D12XBOX_SYNC_FLAG_GL2_VOLATILE | Invalidate and/or flush all cahe lines in the shader's level-2 cache that are tagged volatile (range/margin ignored). |  
| D3D12XBOX_SYNC_FLAG_GL2_RANGE | Only invalidate and/or flush cache lines in the shader's level-2 cache that fall within the given range. |  
| D3D12XBOX_SYNC_FLAG_GL2_MARGIN | Only invalidate and/or flush the cache line in the shader's level-2 cache at the beginning of the given range and the cache line at the end of the given range (aka FIRST_LAST). |  
| D3D12XBOX_SYNC_FLAG_BASE_COHERENCY | Before flushing the caches, check whether any valid graphics contexts are performing in-flight writes within the specified range. |  
| D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_COHERENCY | Before flushing the cache, check whether any in-flight rendering to RenderTarget0 through RenderTarget7 is in progress within the specified range. This check ensures color buffer cache coherence. Coherency means the contents in different memory caches are the same. |  
| D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_COHERENCY | Before flushing the caches, check whether the depth buffer or HTILE surface are in the specified range. |  
| D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_INVALIDATE | Clear and invalidate all cache lines in the color cache. |  
| D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_INVALIDATE | Clear and invalidate all cache lines in the depth cache. |  
| D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_DATA_FLUSH | Flush Color Block data. |  
| D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_DATA_FLUSH | Flush Depth Block data. |  
| D3D12XBOX_SYNC_FLAG_COLOR_BLOCK_META_FLUSH | Flush Color Block metadata. |  
| D3D12XBOX_SYNC_FLAG_DEPTH_BLOCK_META_FLUSH | Flush Depth Block metadata. |  
| D3D12XBOX_SYNC_FLAG_CS_PARTIAL_FLUSH | Ensure that all CSs have finished running before processing more commands through the command processor (CP). |  
| D3D12XBOX_SYNC_FLAG_VS_PARTIAL_FLUSH | Ensure that all VSs have finished running before processing more commands through the command processor (CP). |  
| D3D12XBOX_SYNC_FLAG_PS_PARTIAL_FLUSH | Ensure that all PSs have finished running before processing more commands through the command processor (CP). |  
| D3D12XBOX_SYNC_FLAG_STREAMOUT_FLUSH | Flush the stream-out caches. |  
| D3D12XBOX_SYNC_FLAG_PFP_SYNC_ME | Synchronize the command processor PFP with ME. |  
| D3D12XBOX_SYNC_FLAG_SYNC_CPDMA | Ensure that all CPDMA transactions have finished before processing more commands through the command processor (CP). Also see [D3D12XBOX_SYNC_CONTROL_FLAG_CPDMA_SELECT_ENGINE_PFP](./d3d12xbox_sync_control_flags.md) |  
| D3D12XBOX_SYNC_FLAG_IDLE | Force the GPU to wait until the GPU is idle after performing bottom-of-pipe flushes and before proceeding with top-of-pipe invalidation. |  
| D3D12XBOX_SYNC_FLAG_TOP_MASK | Apply all Top Of Pipe (TOP) flags. |  
| D3D12XBOX_SYNC_FLAG_BOP_MASK | Apply all Bottom Of Pipe (BOP) flags. |  
| D3D12XBOX_SYNC_FLAG_TOP_COMPUTE_MASK | Apply all compute flags that are for Top Of Pipe (TOP). |  
| D3D12XBOX_SYNC_FLAG_BOP_COMPUTE_MASK | Apply all compute flags that are for Bottom Of Pipe (BOP). |  
  
## Remarks  
  
This enumeration is used by the following API items:

* This enumeration is indirectly returned by [ResourceBarrierX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_resourcebarrierx.md) (through the [D3D12XBOX_RESOURCE_BARRIER_SUMMARY_ACTIONS](../structs/d3d12xbox_resource_barrier_summary_actions.md) structure.  
* This enumeration is passed into [SyncTopOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_synctopofpipex.md).  
* This enumeration is passed into [SyncBottomOfPipeX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_syncbottomofpipex.md).  
* This enumeration is passed into [Write32BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write32bitvaluebottomofpipe2x.md).  
* This enumeration is passed into [Write64BitValueBottomOfPipe2X](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_write64bitvaluebottomofpipe2x.md).  
* This enumeration is indirectly passed into [Signal2X](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_signal2x.md).  
* This enumeration is indirectly passed into [WaitX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_waitx.md).  
  
## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)


