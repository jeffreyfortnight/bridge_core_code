---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks::XboxSetGraphicsShaderLimits (Xbox One family)"
description: "Sets graphics shader limits on Xbox."
kindex: XboxSetGraphicsShaderLimits
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks::XboxSetGraphicsShaderLimits (Xbox One family)  

Sets graphics shader limits on Xbox.  

## Syntax  
  
```cpp
void XboxSetGraphicsShaderLimits(  
         const D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](../../../structs/d3d12xbox_graphics_shader_limits_desc.md)&  
  
Describes the graphics shader limits to set.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3DX12PipelineParserCallbacks](./id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

