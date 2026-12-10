---
author: sdgmiller
title: "D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC (Xbox One family)"
description: "Describes a derived graphics-pipeline state object, which can be a D3D12_DEPTH_STENCIL_DESC, D3D12_RASTERIZER_DESC, D3D12_BLEND_DESC, or SampleMask."
kindex: D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC (Xbox One family)  

Describes a derived graphics-pipeline state object.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC {  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE Type;  
    union  
    {  
        D3D12_DEPTH_STENCIL_DESC DepthStencilDesc;  
        D3D12_RASTERIZER_DESC RasterizerDesc;  
        D3D12_BLEND_DESC BlendDesc;  
        UINT SampleMask;  
        D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC PixelShaderOptions;  
        D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC DepthStencilOptions;  
        D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC ShaderLimitsDesc;  
        D3D12XBOX_TESSELLATION_PARAMETERS_DESC TessellationParameters;  
    };  
} D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE](../enums/d3d12xbox_derived_graphics_state_type.md)  
  
A **D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE** enumeration constant that describes the derived graphics pipeline state.
  
*DepthStencilDesc*  
Type: [D3D12_DEPTH_STENCIL_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_depth_stencil_desc)
  
A **D3D12_DEPTH_STENCIL_DESC** structure that contains the depth or stencil description. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*RasterizerDesc*  
Type: [D3D12_RASTERIZER_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_rasterizer_desc)
  
A **D3D12_RASTERIZER_DESC** structure that contains the description of the rasterizer. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_RASTERIZER](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*BlendDesc*  
Type: [D3D12_BLEND_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_blend_desc)  
  
 A [D3D12_BLEND_DESC](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_blend_desc) structure that describes the blend. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_BLEND](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*SampleMask*  
Type: UINT  
  
A value that describes a mask of pixel samples to trace. If this value specifies any of the masked samples, then the trace is activated. The least-significant bit (LSB) is sample 0. Because the non-multisample antialiasing (MSAA) counts as a sample count of 1, the LSB of SampleMask should be set. If set to zero, the pixel is not traced but pixel traces can still be enabled on an invocation basis.  

This provides 32-bit sample coverage. The default value is 0xffffffff. A sample mask determines which samples get updated in all active render targets. The mapping of bits in a sample mask to samples in a multisample render target is the responsibility of an individual application. A sample mask is always applied, whether or not multisampling is enabled, and whether or not an application uses multisample render targets.  

Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SAMPLE_MASK](../enums/d3d12xbox_derived_graphics_state_type.md).  
  
*PixelShaderOptions*  
Type: [D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../tools\tools-console\pix/pix.md)  
  
A **D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC** structure that specifies pixel shader options. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_PIXEL_SHADER_OPTIONS](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*DepthStencilOptions*  
Type: [D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](./cd3d12xbox_depth_stencil_options_desc.md)  
  
A **D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC** structure that specifies the depth stencil options. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL_OPTIONS](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*ShaderLimitsDesc*  
Type: [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](./d3d12xbox_graphics_shader_limits_desc_xs.md)  
  
A **D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC** structure that specifies the graphics shader limits.  Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SHADER_LIMITS](../enums/d3d12xbox_derived_graphics_state_type.md).
  
*TessellationParameters*  
Type: [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](./d3d12xbox_tessellation_parameters_desc.md)  
  
A **D3D12XBOX_TESSELLATION_PARAMETERS_DESC** structure that specifies the tessellation parameters. Valid when **Type** is set to [D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_TESSELLATION_PARAMETERS](../enums/d3d12xbox_derived_graphics_state_type.md).
  
## Remarks

**D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC** derives the new pipeline state object from an existing pipeline state object.
  
This structure is passed into [CreateDerivedGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_createderivedgraphicspipelinestatex.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


