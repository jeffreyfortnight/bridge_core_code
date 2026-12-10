---
author: sdgmiller
title: "D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC (Xbox One family)"
description: "Extended graphics pipeline state description."
kindex: D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC (Xbox One family)  

 State description of the extended graphics pipeline.
 
## Syntax  
  
```cpp
typedef struct D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC {  
    D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE Type;  
    union  
    {  
        D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC PixelShaderOptions;  
        D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC DepthStencilOptions;  
        D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC ShaderLimitsDesc;  
        D3D12XBOX_TESSELLATION_PARAMETERS_DESC TessellationParameters;  
    };  
} D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE](../enums/d3d12xbox_extended_graphics_pipeline_state_type.md)  
  
Specifies how the rest of this structure is to be interpreted.  
  
*PixelShaderOptions*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../tools\tools-console\pix/pix.md)  
  
Specifies the options for the pixel shader.  
  
*DepthStencilOptions*  
Type: [D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](./cd3d12xbox_depth_stencil_options_desc.md)  
  
Specifies the options for the depth stencil.  
  
*ShaderLimitsDesc*  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](./d3d12xbox_graphics_shader_limits_desc_xs.md)  
  
Specifies the shader's limits.  
  
*TessellationParameters*  
Type: [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](./d3d12xbox_tessellation_parameters_desc.md)  
  
Specifies the tessellation parameters.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


