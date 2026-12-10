---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION (Xbox One family)"
description: "Provides settings for the PA_SC_MODE_CNTL_1.PS_ITER_SAMPLE register, for controlling per-sample execution of the pixel shader."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION (Xbox One family)  
  
Provides settings for the **PA_SC_MODE_CNTL_1.PS_ITER_SAMPLE** register, for controlling per-sample execution of the pixel shader.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_ENABLE = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_DISABLE = 2  
} D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_ENABLE | Enable per-sample execution of the pixel shader: that is, allow the shader to compute a unique value per sample. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION_DISABLE | Disable per-sample execution of the pixel shader: that is, don't allow the shader to compute a unique value per sample. |  

  
## Remarks  
  
`D3D12XBOX_PIXEL_SHADER_OPTION_PER_SAMPLE_ITERATION` provides settings for the **PA_SC_MODE_CNTL_1.PS_ITER_SAMPLE** register, for controlling per-sample execution of the pixel shader. 
[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration.
The mainstream paths to setting pixel shader options are [CreateGraphicsPipelineStateX](../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md) and [CreateDerivedGraphicsPipelineStateX](../structs/d3d12xbox_derived_graphics_state_desc.md).

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

