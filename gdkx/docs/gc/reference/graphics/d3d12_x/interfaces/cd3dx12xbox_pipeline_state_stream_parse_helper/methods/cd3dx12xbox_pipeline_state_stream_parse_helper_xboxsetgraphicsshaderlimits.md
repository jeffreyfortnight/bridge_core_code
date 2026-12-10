---
author: sdgmiller
title: "XboxSetGraphicsShaderLimits (Xbox One family)"
description: "Initializes the GraphicsShaderLimitsX member of a CD3DX12XBOX_PIPELINE_STATE_STREAM object with the value of the desc parameter."
kindex: XboxSetGraphicsShaderLimits
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# XboxSetGraphicsShaderLimits (Xbox One family)  

Initializes the **GraphicsShaderLimitsX** member of a [CD3DX12XBOX_PIPELINE_STATE_STREAM](../../../structs/cd3dx12xbox_pipeline_state_stream.md) object with the value of the *desc* parameter.

## Syntax  
  
```cpp
void XboxSetGraphicsShaderLimits(  
         const D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](../../../structs/d3d12xbox_derived_graphics_state_desc.md)&  
  
The value to which to initialize **GraphicsShaderLimitsX**.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3dx12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER](./cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetdepthstenciloptions.md)

