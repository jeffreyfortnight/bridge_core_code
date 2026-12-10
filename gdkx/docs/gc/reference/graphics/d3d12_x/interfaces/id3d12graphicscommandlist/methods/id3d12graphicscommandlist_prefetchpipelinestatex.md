---
author: sdgmiller
title: "PrefetchPipelineStateX (Xbox One family)"
description: "Prefetches the specified pipeline state."
kindex: ID3D12GraphicsCommandList::PrefetchPipelineStateX
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::PrefetchPipelineStateX (Xbox One family)  

Prefetches the shader program binaries within the specified pipeline state into the graphics level 2 cache.

## Syntax  
  
```cpp
void PrefetchPipelineStateX(  
         ID3D12PipelineState* pPipelineState,  
         UINT64 ShaderPrefetchSizeBytes,  
         D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS PipelineStateFlags,  
         D3D12XBOX_PREFETCH_MEMORY_FLAGS Flags  
)  
```  
  
### Parameters  
  
*pPipelineState* &nbsp;&nbsp;\_In\_  
Type: ID3D12PipelineState*  

The pipeline state object to fetch.

*ShaderPrefetchSizeBytes* &nbsp;&nbsp;\_In\_  
Type: UINT64  

The amount of memory, in bytes, to prefetch from the beginning of each selected shader program within the pipeline state object.

*PipelineStateFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS](../../../enums/d3d12xbox_prefetch_pipeline_state_flags.md)

Flags that select which shader programs within the pipeline state object should be prefetched.

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PREFETCH_MEMORY_FLAGS](../../../enums/d3d12xbox_prefetch_memory_flags.md)

Flags that control the nature of the prefetching operation.

### Return value

Type: void

## Remarks

The implementation of PrefetchPipelineStateX effectively calls the [PrefetchMemoryX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md) API once for each selected shader program within the pipeline state object, using the base address of the shader program and the size specified by the ShaderPrefetchSizeBytes parameter.
  
## Requirements  
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Library:** d3d12_x.lib or d3d12_xs.lib
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[PrefetchMemoryX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md)

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)


