---
author: sdgmiller
title: "D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER (Xbox One family)"
description: "Provides settings for the DB_SHADER_CONTROL.DEPTH_BEFORE_SHADER register, for controlling the timing of pixel shader depth testing."
kindex: D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER (Xbox One family)  
  
Provides settings for the **DB_SHADER_CONTROL.DEPTH_BEFORE_SHADER** register, for controlling the timing of testing of the pixel shader depth.  
  
## Syntax
  
```cpp
typedef enum D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER
{  
    D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_DEFAULT = 0,  
    D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_ENABLE = 1,  
    D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_DISABLE = 2  
} D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER  
```  
  
## Constants
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_DEFAULT | Use the settings defined by the current pixel shader. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_ENABLE | Perform a depth check before the pixel shader  runs. |  
| D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER_DISABLE | Perform a depth check after the pixel shader  runs. |  
  
## Remarks
  
`D3D12XBOX_PIXEL_SHADER_OPTION_DEPTH_BEFORE_SHADER` provides settings for the **DB_SHADER_CONTROL.DEPTH_BEFORE_SHADER** register, for controlling the timing of testing of the pixel shader depth. 

[D3D12XBOX_PIXEL_SHADER_OPTIONS_DESC](../structs/d3d12xbox_pixel_shader_options_desc.md) uses this enumeration.  
  
By default, the shader is run after depth processing. In this mode:

* The shader is prevented from killing samples.
* Pixel processing (alpha test, alpha to coverage, coverage to mask, mask export, and z/stencil exports) is prevented from affecting the depth operation.
* The shader and pixel processes are prevented from disallowing EarlyZ.
* ZPass counts are counted after the Z test; culling that's based on the shader and alpha no longer reduces the ZPass counts.  
  
## Requirements
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also
  
[CreateGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_creategraphicspipelinestatex.md)  
[CreateDerivedGraphicsPipelineStateX](../interfaces/id3d12device/methods/id3d12device_createderivedgraphicspipelinestatex.md)  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

