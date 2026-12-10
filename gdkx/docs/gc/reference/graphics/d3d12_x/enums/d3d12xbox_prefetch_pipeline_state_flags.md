---
author: sdgmiller
title: "D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS (Xbox One family)"
description: "Provides flags that specify which shaders from the pipeline state object are to be retrieved for pipeline prefetch operations."
kindex: D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS (Xbox One family)  

Provides flags that specify which shaders from the pipeline state object are to be retrieved for pipeline prefetch operations.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS
{  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_CS = 0x01,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_PS = 0x02,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_VS = 0x04,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_GS = 0x08,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_ES = 0x10,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_HS = 0x20,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_LS = 0x40,  
    D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_GRAPHICS = 0x7E,  
} D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_CS | Prefetch the compute shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_PS | Prefetch the pixel shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_VS | Prefetch the vertex shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_GS | Prefetch the geometry shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_ES | Prefetch the export shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_HS | Prefetch the hull shader state.  |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_LS | Prefetch the load shader state. |  
| D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAG_GRAPHICS | A combination of all graphics shader stages: CS, PS, VS, GS, ES, HS, and LS. Use this constant to prefetch all shaders associated with the graphics pipeline. |  
  
## Remarks  

`D3D12XBOX_PREFETCH_PIPELINE_STATE_FLAGS` provides flags that specify which shaders from the pipeline state object are to be retrieved for pipeline prefetch operations. 
[PrefetchPipelineStateX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_prefetchpipelinestatex.md) uses this enumeration. 
For information about prefetch memory operations, see [PrefetchMemoryX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_prefetchmemoryx.md). 

## Requirements  
  
**Header:** d3d12_x.h and d3d12_xs.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

