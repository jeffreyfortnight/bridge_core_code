---
author: sdgmiller
title: "D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE (Xbox One family)"
description: "Specifies the type of a structure stored in an extended graphics-pipeline state object."
kindex: D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE (Xbox One family)  

Specifies the type of a structure stored in an extended graphics-pipeline state object.   

## Syntax  
  
```cpp
typedef enum D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE    
{  
    D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_PIXEL_SHADER_OPTIONS = 0,  
    D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DEPTH_STENCIL_OPTIONS = 1,  
    D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_SHADER_LIMITS = 2,  
    D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TESSELLATION_PARAMETERS = 3  
} D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_PIXEL_SHADER_OPTIONS | The structure is a [D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md). |  
| D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DEPTH_STENCIL_OPTIONS | The structure is a [D3D12XBOX_DEPTH_STENCIL_OPTIONS_DESC](../structs/d3d12xbox_depth_stencil_options_desc.md). |  
| D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_SHADER_LIMITS | The structure is a [D3D12XBOX_GRAPHICS_SHADER_LIMITS_DESC](../structs/d3d12xbox_graphics_shader_limits_desc.md). |  
| D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TESSELLATION_PARAMETERS | The structure is a [D3D12XBOX_TESSELLATION_PARAMETERS_DESC](../structs/d3d12xbox_tessellation_parameters_desc.md). |  
  
## Remarks  
  
`D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_TYPE`  specifies the type of a structure stored in an extended graphics-pipeline state object. 
This enum is used by the [D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md) structure. 
For information about extended compute pipeline state type, see [D3D12XBOX_EXTENDED_COMPUTE_PIPELINE_STATE_TYPE](./d3d12xbox_extended_compute_pipeline_state_type.md).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  


