---
author: sdgmiller
title: "PrefetchPipelineStateX (Xbox Series consoles)"
description: "Prefetches the specified pipeline state."
kindex: ID3D12GraphicsCommandList6::PrefetchPipelineStateX
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::PrefetchPipelineStateX (Xbox Series consoles)  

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
Type: [D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS](../gc\reference\graphics\d3d12_x\enums/d3d12xbox_prefetch_pipeline_state_flags.md)  
  
Flags that select which shader programs within the pipeline state object should be prefetched.    
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PREFETCH_MEMORY_FLAGS](../gc\reference\graphics\d3d12_x\enums/d3d12xbox_prefetch_memory_flags.md)  
  
Flags that control the nature of the prefetching operation.    
  
  
### Return value  
Type: void
  
None.
  
## Remarks  
  
The implementation of PrefetchPipelineStateX effectively calls the [PrefetchMemoryX](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist\methods/id3d12graphicscommandlist_prefetchmemoryx.md) API once for each selected shader program within the pipeline state object, using the base address of the shader program and the size specified by the ShaderPrefetchSizeBytes parameter.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

  
  


