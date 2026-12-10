---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT (Xbox One family)"
description: "Forces Z exports to be less than or greater than the source Z value, DB_SHADER_CONTROL.CONSERVATIVE_Z_EXPORT."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT (Xbox One family)  
  
Forces Z exports to be less than or greater than the source Z value, **DB_SHADER_CONTROL.CONSERVATIVE_Z_EXPORT**.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_ANY_Z = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_LESS_THAN_Z = 2,  
    D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_GREATER_THAN_Z = 3  
} D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_ANY_Z | The exported Z can have any value. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_LESS_THAN_Z | The exported Z is assumed to be less than the source Z. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT_GREATER_THAN_Z | The exported Z is assumed to be greater than the source Z. |  
  
## Remarks  
  
`D3D12XBOX_PIXEL_SHADER_OPTION_CONSERVATIVE_Z_EXPORT` forces Z exports to be less than or greater than the source Z value, **DB_SHADER_CONTROL.CONSERVATIVE_Z_EXPORT**. 
[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration. 
The mainstream paths to setting pixel shader options are [CreateGraphicsPipelineStateX](../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md) and [CreateDerivedGraphicsPipelineStateX](../structs/d3d12xbox_derived_graphics_state_desc.md).
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

