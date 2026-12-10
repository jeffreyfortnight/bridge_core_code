---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE (Xbox Series consoles)"
description: "Contains the HTile settings to program.  "
kindex: D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE (Xbox Series consoles)  

Contains the HTile settings to program.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE {  
    D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE HtileEncodingType;  
} D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE  
```
  
### Members  
  
*HtileEncodingType*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE](../enums/d3d12xbox_shading_rate_settings_htile_mode_type.md)  
  
The desired encoding
  
## Remarks  

Before using the [RSSetShadingRateX](../interfaces/ID3D12GraphicsCommandList5/methods/id3d12graphicscommandlist5_rssetshadingratex.md) 
function with this structure, you must set a depth stencil view. If no depth 
stencil view is set, the function does nothing.

Overrides DB_HTILE_SURFACE.VRS_HTILE_ENCODING field of the currently set depth 
stencil view. The override is not shadowed by the driver and will be reset each 
time a new depth stencil view is set.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

