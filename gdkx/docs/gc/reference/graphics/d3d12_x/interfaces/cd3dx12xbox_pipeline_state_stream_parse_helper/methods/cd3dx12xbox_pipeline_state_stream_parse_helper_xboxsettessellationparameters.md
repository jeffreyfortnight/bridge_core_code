---
author: sdgmiller
title: "XboxSetTessellationParameters (Xbox One family)"
description: "Initializes the TessellationParametersX member of PipelineStream using the value of the desc parameter."
kindex: XboxSetTessellationParameters
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# XboxSetTessellationParameters (Xbox One family)  

Initializes the **TessellationParametersX** member of a [CD3DX12XBOX_PIPELINE_STATE_STREAM](../../../structs/cd3dx12xbox_pipeline_state_stream.md) object.


## Syntax  
  
```cpp
void XboxSetTessellationParameters(  
         const D3D12XBOX_TESSELLATION_PARAMETERS_DESC& desc  
)  
```  
  
### Parameters  
  
*desc* &nbsp;&nbsp;  
Type: [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](../../../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md)&  
  
A **D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC** structure the contains the values with which to initialize **TessellationParametersX**.
  
### Return value

Type: void
  
## Requirements  
  
**Library:** Use d3d12_x.h (inline function)

**Supported platforms:** Xbox One family  
  
## See also

[CD3DX12XBOX_PIPELINE_STATE_STREAM_PARSE_HELPER](./cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetdepthstenciloptions.md)  
[CD3DX12XBOX_PIPELINE_STATE_STREAM](../../../structs/cd3dx12xbox_pipeline_state_stream.md)  
[XboxSetTessellationParameters](../../id3dx12pipelineparsercallbacks/methods/id3dx12pipelineparsercallbacks_xboxsettessellationparameters.md)

