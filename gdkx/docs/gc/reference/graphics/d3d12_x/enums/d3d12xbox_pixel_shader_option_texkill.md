---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL (Xbox One family)"
description: "Provides settings for DB_SHADER_CONTROL.KILL_ENABLE, which controls a pixel shader's ability to kill pixels."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL (Xbox One family)  

Provides settings for **DB_SHADER_CONTROL.KILL_ENABLE**, which controls a pixel shader's ability to kill pixels.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_ENABLE = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_DISABLE = 2  
} D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_ENABLE | Shader can kill pixels by using [texkill](https://learn.microsoft.com/windows/desktop/direct3dhlsl/texkill---ps). |  
| D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL_DISABLE | Shader can't kill pixels by using [texkill](https://learn.microsoft.com/windows/desktop/direct3dhlsl/texkill---ps). |  
  
## Remarks  
  
`D3D12XBOX_PIXEL_SHADER_OPTION_TEXKILL` provides settings for **DB_SHADER_CONTROL.KILL_ENABLE**, which controls a pixel shader's ability to kill pixels. 
[D3D12XBOX_EXTENDED_GRAPHICS_PIPELINE_STATE_DESC](../structs/d3d12xbox_extended_graphics_pipeline_state_desc.md) uses this enumeration. For more information about setting pixel shader options, see [XboxSetPixelShaderOptions](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md). 
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

