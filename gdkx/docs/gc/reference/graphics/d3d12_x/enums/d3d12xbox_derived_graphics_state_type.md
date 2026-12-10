---
author: sdgmiller
title: "D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE (Xbox One family)"
description: "The type of a derived graphics-pipeline state object."
kindex: D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE (Xbox One family)  

The type of a derived graphics-pipeline state object.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE
{  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL = 0,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_RASTERIZER = 1,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_BLEND = 2,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SAMPLE_MASK = 3,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_PIXEL_SHADER_OPTIONS = 4,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL_OPTIONS = 5,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SHADER_LIMITS = 6,  
    D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_TESSELLATION_PARAMETERS = 7  
} D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL | Depth and stencil |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_RASTERIZER | Rasterizer |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_BLEND | Blend |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SAMPLE_MASK | Sample mask |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_PIXEL_SHADER_OPTIONS | Pixel shader options |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_DEPTH_STENCIL_OPTIONS | Depth stencil options |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_SHADER_LIMITS | Shader limits |  
| D3D12XBOX_DERIVED_GRAPHICS_STATE_TYPE_TESSELLATION_PARAMETERS | Tessellation parameters |  
  
## Remarks  
  
This enumeration is used to set the value of the **Type** member in the [D3D12XBOX_DERIVED_GRAPHICS_STATE_DESC](../structs/d3d12xbox_derived_graphics_state_desc.md) structure. It defines the type of an object that the structure contains.

For more information about the graphics pipeline, see [Pipelines and Shaders with Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/pipelines-and-shaders-with-directx-12).

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

