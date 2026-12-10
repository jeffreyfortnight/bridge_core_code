---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP (Xbox One family)"
description: "Setting that controls pixel shader depth testing (DB_SHADER_CONTROL. EXEC_ON_NOOP)."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP (Xbox One family)  

Provides settings for the **DB_SHADER_CONTROL.EXEC_ON_NOOP** register that controlsv testing of the pixel shader depth.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_ENABLE = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_DISABLE = 2  
} D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_DEFAULT | Uses the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_ENABLE | Enables pixel shader execution even if no color or depth is exported. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_NOOP_DISABLE | Disables pixel shader execution if no color or depth is exported. |  
  
## Remarks  
  
[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration.
  
Use these settings when the pixel shader has a desired side effect that is not covered by the other pixel shader flags used to pass pixels.

> **Note:**    
> The shader executes even if nothing uses the shader's color or depth exports.

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[XboxSetPixelShaderOptions](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)
  

