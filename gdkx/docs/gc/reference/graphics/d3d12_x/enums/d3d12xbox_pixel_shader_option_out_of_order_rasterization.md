---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION (Xbox One family)"
description: "Establishes the level of Out-of-Order (OoO) rasterization."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION (Xbox One family)  

Establishes the level of Out-of-Order (OoO) rasterization.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION    
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_DISABLED = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_0 = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_1 = 2,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_2 = 3,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_3 = 4,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_4 = 5,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_5 = 6,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_6 = 7,  
    D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_7 = 8,  
} D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_DISABLED | Out-of-Order rasterization is disabled. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_0 | The lowest watermark. Primitive groups are switched frequently, which favors reduced parameter-cache pressure at the cost of reduced texture-cache locality. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_1 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_2 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_3 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_4 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_5 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_6 | |  
| D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_7 | The highest watermark. Primitive groups are switched infrequently, which favors increased texture-cache locality at the cost of increased parameter-cache pressure. |  
  
## Remarks  
  
The watermark values control how frequently primitive groups are switched, which introduces a trade-off between favoring lower parameter-cache pressure and higher texture-cache locality. Values at the low end (**D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_0**) switch primitive groups frequently, which reduces parameter-cache pressure but worsens texture locality. Values at the high end (**D3D12XBOX_PIXEL_SHADER_OPTION_OUT_OF_ORDER_RASTERIZATION_ENABLED_WATER_MARK_7**) switch primitive groups less frequently, which increases texture locality but also increases parameter-cache pressure. Values in the middle represent a balance between these two extremes.  

[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[XboxSetPixelShaderOptions](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)

