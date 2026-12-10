---
author: sdgmiller
title: "ID3DX12PipelineParserCallbacks::XboxSetPixelShaderOptions (Xbox One family)"
description: "Sets pixel shader options on Xbox."
kindex: XboxSetPixelShaderOptions
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DX12PipelineParserCallbacks::XboxSetPixelShaderOptions (Xbox One family)  

Sets pixel shader options on Xbox.  

## Syntax  
  
```cpp
void XboxSetPixelShaderOptions(  
         const D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../../../structs/d3d12xbox_pixel_shader_options_desc.md)&  
  
Describes the pixel shader options to set.  
  
### Return value
 
Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3DX12PipelineParserCallbacks](./id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

