---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER (Xbox One family)"
description: "Provides settings for the DB_SHADER_CONTROL.Z_ORDER register  that controls pixel shader depth testing."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER (Xbox One family)  

Provides settings for the **DB_SHADER_CONTROL.Z_ORDER** register  that controls testing of the pixel shader's depth.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_LATE_Z = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_EARLY_Z_THEN_LATE_Z = 2,  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_RE_Z = 3,  
    D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_EARLY_Z_THEN_RE_Z = 4  
} D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_LATE_Z | Set the testing preference to LATE_Z. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_EARLY_Z_THEN_LATE_Z | Set the testing preference to EARLY_Z followed by LATE_Z. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_RE_Z | Set the testing preference to RE_Z. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_ZORDER_EARLY_Z_THEN_RE_Z | Set the testing preference to EARLY_Z followed by RE_Z. |  
  
## Remarks  
  
[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration to indicate the shader's preference for the type of Z-testing to be used.  
  
_THEN_ for early Z allows the shader to indicate a preference for when EARLY_Z can't be used. If RE_Z can't be used, then LATE_Z will be used.  
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[XboxSetPixelShaderOptions](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)

