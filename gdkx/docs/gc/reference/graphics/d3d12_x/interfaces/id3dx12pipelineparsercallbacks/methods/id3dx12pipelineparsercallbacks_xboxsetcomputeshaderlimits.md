---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks::XboxSetComputeShaderLimits (Xbox One family)"
description: "Sets the compute shader limits on Xbox."
kindex: XboxSetComputeShaderLimits
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks::XboxSetComputeShaderLimits (Xbox One family)  

Sets the compute shader limits on Xbox.  

## Syntax  
  
```cpp
void XboxSetComputeShaderLimits(  
         const D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_COMPUTE_SHADER_LIMITS_DESC](../../../structs/d3d12xbox_derived_graphics_state_desc.md)&  
  
Describes the compute shader limitations to set.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3DX12PipelineParserCallbacks](./id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

