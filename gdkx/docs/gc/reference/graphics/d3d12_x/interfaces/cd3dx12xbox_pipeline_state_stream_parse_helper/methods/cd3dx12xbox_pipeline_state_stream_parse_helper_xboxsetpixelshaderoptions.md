---
author: sdgmiller
title: "XboxSetPixelShaderOptions (Xbox One family)"
description: "Initializes the PixelShaderOptionsX member of PipelineStream using the value of the desc parameter."
kindex: XboxSetPixelShaderOptions
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# XboxSetPixelShaderOptions (Xbox One family)  

Initializes the **PixelShaderOptionsX** member of a [CD3DX12XBOX_PIPELINE_STATE_STREAM](../../../structs/cd3dx12xbox_pipeline_state_stream.md) object.


## Syntax  
  
```cpp
void XboxSetPixelShaderOptions(  
         const D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type:[ D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../../../structs/d3d12xbox_pixel_shader_options_desc.md)&  

A **D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC** structure the contains the values with which to initialize **PixelShaderOptionsX**.
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3dx12_x.h
  
**Library:** Use d3d12_x.h (inline function)
  
**Supported platforms:** Xbox One family  
  
## See also

[CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER](./cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetdepthstenciloptions.md)  
[CD3DX12XBOX_PIPELINE_STATE_STREAM](../../../structs/cd3dx12xbox_pipeline_state_stream.md)  
[XboxSetPixelShaderOptions](../tools\tools-console\pix/pix.md)


