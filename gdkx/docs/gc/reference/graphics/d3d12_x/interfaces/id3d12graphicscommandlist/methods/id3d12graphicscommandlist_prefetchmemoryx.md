---
author: sdgmiller
title: "PrefetchMemoryX (Xbox One family)"
description: "Prefetches memory at the specified address."
kindex: ID3D12GraphicsCommandList::PrefetchMemoryX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::PrefetchMemoryX (Xbox One family)  

Prefetches memory at the specified address into the graphics level 2 cache.

## Syntax  
  
```cpp
void PrefetchMemoryX(  
         D3D12_GPU_VIRTUAL_ADDRESS BaseAddress,  
         UINT64 SizeBytes,  
         D3D12XBOX_PREFETCH_MEMORY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*BaseAddress* &nbsp;&nbsp;\_In\_  
Type: [D3D12_GPU_VIRTUAL_ADDRESS](https://learn.microsoft.com/windows/win32/direct3d12/d3d12_gpu_virtual_address)  

The base address.

*SizeBytes* &nbsp;&nbsp;\_In\_  
Type: UINT64  

The amount of memory to prefetch.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PREFETCH_MEMORY_FLAGS](../../../enums/d3d12xbox_prefetch_memory_flags.md)  

Flags for the prefetch operation, including the ability to select which engine within the command processor is used to initiate the prefetch. 

### Return value

Type: void
  
None.  

## Remarks

Memory prefetch is performed using the CPDMA unit of the command processor.
The CPDMA unit can queue up to two outstanding copies at a time without blocking; further simultaneous requests will stall the command processor until sufficient CPDMA operations complete to unblock the queue.
When CPDMA requests are submitted, there is a 2-entry FIFO queue on the command processor ME and PFP engines. 
Requests are submitted to the CPDMA unit from the PFP and ME queues in a round-robin fashion.
  
## Requirements  
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Library:** d3d12_x.lib or d3d12_xs.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

[PrefetchPipelineStateX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)


