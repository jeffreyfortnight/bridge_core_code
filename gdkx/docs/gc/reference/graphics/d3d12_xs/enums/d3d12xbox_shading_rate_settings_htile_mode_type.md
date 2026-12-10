---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE (Xbox Series consoles)"
description: "VRS HTile format programming."
kindex: D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE (Xbox Series consoles)  

VRS HTile format programming.

## Syntax  
  
```cpp
enum D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE    
{  
    D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_DISABLE = 0,  
    D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_2BIT_ENCODING = 1,  
    D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_4BIT_ENCODING = 2  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_DISABLE | No VRS bits are included in the format   |  
| D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_2BIT_ENCODING | 2 bits of VRS are included in HTile. The HTile format is always stencil-type and the 2b of empty space are used. Allows only for coarser rates. |  
| D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE_TYPE_4BIT_ENCODING | 4 bits of VRS are included in HTile. The HTile format is always stencil-type and the 4b take away one of the Stencil Pretest Fields (wasn't used by the driver anyway). Allows for both coarser and finer rates.  |  
  
## Remarks  
  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

