---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL (Xbox One family)"
description: "Provides settings for the DB_SHADER_CONTROL.EXEC_ON_HIER_FAIL register, for controlling pixel shader depth testing."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL (Xbox One family)  

Provides settings for the **DB_SHADER_CONTROL.EXEC_ON_HIER_FAIL** register, for controllingtesting of the pixel shader depth.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_ENABLE = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_DISABLE = 2  
} D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_ENABLE |  The shader runs even if the Hierarchical Z or Hierarchical Stencil tests would discard the quad being tested. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_EXEC_ON_HIER_FAIL_DISABLE | The shader does not run if the Hierarchical Z or Hierarchical Stencil tests would discard the quad being tested. |  
  
## Remarks  
  
[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration.

Use these settings for any failing or passing samples (DEPTH_BEFORE_SHADER=0) when the pixel shader has a desired side effect not covered by the other pixel shader flags.

EarlyZ and ReZ kills will still stop the shader from running.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[XboxSetPixelShaderOptions](../interfaces/cd3dx12xbox_pipeline_state_stream_parse_helper/methods/cd3dx12xbox_pipeline_state_stream_parse_helper_xboxsetpixelshaderoptions.md)

