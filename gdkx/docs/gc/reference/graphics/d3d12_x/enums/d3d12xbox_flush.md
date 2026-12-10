---
author: sdgmiller
title: "D3D12XBOX_FLUSH (Xbox One family)"
description: "Specifies flags that control ID3D12GraphicsCommandList::FlushPipelineX and ID3D12CommandQueue::SignalX."
kindex: D3D12XBOX_FLUSH
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FLUSH (Xbox One family)  

Specifies flags that control [FlushPipelineX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_flushpipelinex.md) and SignalX](id3d12commandqueue_signalx.md).  

## Syntax  

```cpp
typedef enum D3D12XBOX_FLUSH  : UINT  
{  
    D3D12XBOX_FLUSH_NONE = 0x00000000,  
    D3D12XBOX_FLUSH_TOP_BASE_COHERENCY = 0x00000001,  
    D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_COHERENCY = 0x00000040,  
    D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_COHERENCY = 0x00004000,  
    D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_INVALIDATE = 0x02000000,  
    D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_INVALIDATE = 0x04000000,  
    D3D12XBOX_FLUSH_TOP_TEXTURE_L1_INVALIDATE = 0x00400000,  
    D3D12XBOX_FLUSH_TOP_TEXTURE_L2_INVALIDATE = 0x00800000,  
    D3D12XBOX_FLUSH_TOP_TEXTURE_L2_WRITEBACK = 0x00040000,  
    D3D12XBOX_FLUSH_TOP_KCACHE_INVALIDATE = 0x08000000,  
    D3D12XBOX_FLUSH_TOP_ICACHE_INVALIDATE = 0x20000000,  
    D3D12XBOX_FLUSH_TOP_SELECT_ENGINE_PFP = 0x80000000,  
    D3D12XBOX_FLUSH_TOP_PFP_SYNC_ME = 0x40000000,  
    D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_DATA = 0x00000004,  
    D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_DATA = 0x00000008,  
    D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_META = 0x00000010,  
    D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_META = 0x00000020,  
    D3D12XBOX_FLUSH_BOP_TEXTURE_L1_INVALIDATE = 0x00001000,  
    D3D12XBOX_FLUSH_BOP_TEXTURE_L2_INVALIDATE = 0x00002000,  
    D3D12XBOX_FLUSH_BOP_TEXTURE_L2_WRITEBACK = 0x00000800,  
    D3D12XBOX_FLUSH_BOP_CS_PARTIAL = 0x00020000,  
    D3D12XBOX_FLUSH_BOP_VS_PARTIAL = 0x00100000,  
    D3D12XBOX_FLUSH_BOP_PS_PARTIAL = 0x01000000,  
    D3D12XBOX_FLUSH_BOP_STREAMOUT = 0x00000400,  
    D3D12XBOX_FLUSH_IDLE = 0x00200000,  
    D3D12XBOX_FLUSH_TOP_MASK = D3D12XBOX_FLUSH_TOP_BASE_COHERENCY | D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_COHERENCY | D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_COHERENCY | D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_INVALIDATE | D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_INVALIDATE | D3D12XBOX_FLUSH_TOP_TEXTURE_L1_INVALIDATE | D3D12XBOX_FLUSH_TOP_TEXTURE_L2_INVALIDATE | D3D12XBOX_FLUSH_TOP_TEXTURE_L2_WRITEBACK | D3D12XBOX_FLUSH_TOP_KCACHE_INVALIDATE | D3D12XBOX_FLUSH_TOP_ICACHE_INVALIDATE | D3D12XBOX_FLUSH_TOP_SELECT_ENGINE_PFP | D3D12XBOX_FLUSH_TOP_PFP_SYNC_ME,  
    D3D12XBOX_FLUSH_BOP_MASK = D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_DATA | D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_DATA | D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_META | D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_META | D3D12XBOX_FLUSH_BOP_TEXTURE_L1_INVALIDATE | D3D12XBOX_FLUSH_BOP_TEXTURE_L2_INVALIDATE | D3D12XBOX_FLUSH_BOP_TEXTURE_L2_WRITEBACK | D3D12XBOX_FLUSH_BOP_CS_PARTIAL | D3D12XBOX_FLUSH_BOP_VS_PARTIAL | D3D12XBOX_FLUSH_BOP_PS_PARTIAL | D3D12XBOX_FLUSH_BOP_STREAMOUT,  
    D3D12XBOX_FLUSH_TOP_COMPUTE_MASK = D3D12XBOX_FLUSH_TOP_TEXTURE_L1_INVALIDATE | D3D12XBOX_FLUSH_TOP_TEXTURE_L2_INVALIDATE | D3D12XBOX_FLUSH_TOP_TEXTURE_L2_WRITEBACK | D3D12XBOX_FLUSH_TOP_KCACHE_INVALIDATE | D3D12XBOX_FLUSH_TOP_ICACHE_INVALIDATE,  
    D3D12XBOX_FLUSH_BOP_COMPUTE_MASK = D3D12XBOX_FLUSH_BOP_TEXTURE_L1_INVALIDATE | D3D12XBOX_FLUSH_BOP_TEXTURE_L2_INVALIDATE | D3D12XBOX_FLUSH_BOP_TEXTURE_L2_WRITEBACK | D3D12XBOX_FLUSH_BOP_CS_PARTIAL,  
} D3D12XBOX_FLUSH  
```  

## Constants  

| Constant | Description |
| --- | --- |
| D3D12XBOX_FLUSH_NONE | No flags |  
| D3D12XBOX_FLUSH_TOP_BASE_COHERENCY | Before flushing the caches, checks whether any valid graphics contexts are performing in-flight writes within the specified range. |  
| D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_COHERENCY | Before flushing the cache, checks whether any in-flight rendering to RenderTarget0 through RenderTarget7 is in progress within the specified range. This check ensures color buffer cache coherence. Coherency means the contents in different memory caches are the same. |
| D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_COHERENCY | Before flushing the caches, Checks whether the depth buffer or HTILE surface are in the specified range. |  
| D3D12XBOX_FLUSH_TOP_COLOR_BLOCK_INVALIDATE | Clears and invalidates all cache lines in the color cache. |  
| D3D12XBOX_FLUSH_TOP_DEPTH_BLOCK_INVALIDATE | Clears and invalidates all cache lines in the depth cache. |  
| D3D12XBOX_FLUSH_TOP_TEXTURE_L1_INVALIDATE | Clears and invalidates all cache lines in the level-1 texture cache. |  
| D3D12XBOX_FLUSH_TOP_TEXTURE_L2_INVALIDATE | Clears and invalidates all cache lines in the level-2 texture cache. |  
| D3D12XBOX_FLUSH_TOP_TEXTURE_L2_WRITEBACK | For Writeback and Invalidate, this flag flushes the level-2 texture cache. Anything that's to be written back gets written back immediately, but this flag doesn't necessarily invalidate the cache lines. |  
| D3D12XBOX_FLUSH_TOP_KCACHE_INVALIDATE | Clears and invalidates all cache lines in the constant cache. KCACHE is the shader's scalar vector cache. |  
| D3D12XBOX_FLUSH_TOP_ICACHE_INVALIDATE | Clears and invalidates all cache lines in the shader instruction cache. ICACHE is the shader program cache. |  
| D3D12XBOX_FLUSH_TOP_SELECT_ENGINE_PFP | This flag instructs the pre-fetch parser engine (PFP) to perform the cache flushes that are specified by the top-of-pipe flags above, instead of the Memory Engine (ME). |  
| D3D12XBOX_FLUSH_TOP_PFP_SYNC_ME | Synchronizes the command processor PFP with ME. |  
| D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_DATA | Flushes Color Block data.  |  
| D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_DATA | Flushes Depth Block data. |  
| D3D12XBOX_FLUSH_BOP_COLOR_BLOCK_META | Flushes Color Block metadata. |  
| D3D12XBOX_FLUSH_BOP_DEPTH_BLOCK_META | Flushes Depth Block metadata. |  
| D3D12XBOX_FLUSH_BOP_TEXTURE_L1_INVALIDATE | Clears and invalidates all cache lines in the level-1 texture cache. |  
| D3D12XBOX_FLUSH_BOP_TEXTURE_L2_INVALIDATE | Clears and invalidates all cache lines in the level-2 texture cache. |  
| D3D12XBOX_FLUSH_BOP_TEXTURE_L2_WRITEBACK | For Writeback and Invalidate, this flag flushes the level-2 texture cache. Anything that's to be written back gets written back immediately, but this flag doesn't necessarily invalidate the cache lines. |  
| D3D12XBOX_FLUSH_BOP_CS_PARTIAL | Ensures that all CSs have finished running before processing more commands through the command processor (CP). |
| D3D12XBOX_FLUSH_BOP_VS_PARTIAL | Ensures that all VSs have finished running before processing more commands through the command processor (CP). |
| D3D12XBOX_FLUSH_BOP_PS_PARTIAL | Ensures that all PSs have finished running before processing more commands through the command processor (CP). |
| D3D12XBOX_FLUSH_BOP_STREAMOUT | Flushes the stream-out caches. |
| D3D12XBOX_FLUSH_IDLE | Forces the GPU to wait until the GPU is idle after performing bottom-of-pipe flushes and before proceeding with top-of-pipe invalidation. |  
| D3D12XBOX_FLUSH_TOP_MASK | Combines all Top Of Pipe (TOP) flags. |  
| D3D12XBOX_FLUSH_BOP_MASK | Combines all Bottom Of Pipe (BOP) flags. |  
| D3D12XBOX_FLUSH_TOP_COMPUTE_MASK | Combines all compute flags that are for Top Of Pipe. |  
| D3D12XBOX_FLUSH_BOP_COMPUTE_MASK | Combines all compute flags that are for Bottom Of Pipe (BOP). |  

## Remarks  

This enumeration is used by the following API items:

* This enumeration is used by the [D3D12XBOX_RESOURCE_BARRIER_ACTIONS](./d3d12xbox_resource_barrier_actions.md) enumeration.  
* This enumeration is returned by [D3D12GetFlushFromResourceBarrierActionsX](../functions/d3d12getflushfromresourcebarrieractionsx.md).  
* This enumeration is passed into [FlushPipelineX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_flushpipelinex.md).  
* This enumeration is passed into [SignalX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_signalx.md).  

## Requirements  

**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


