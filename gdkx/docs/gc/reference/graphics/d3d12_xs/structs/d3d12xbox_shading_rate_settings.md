---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS (Xbox Series consoles)"
description: "A union of extended VRS settings.  "
kindex: D3D12XBOX_SHADING_RATE_SETTINGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS (Xbox Series consoles)  

A union of extended VRS settings.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADING_RATE_SETTINGS {  
    D3D12XBOX_SHADING_RATE_SETTINGS_TYPE Type;  
    union  
    {  
        D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS Combiners;  
        D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS PixelCenterOffsets;  
        D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE HTileMode;  
        D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE CMaskVrsHintMode;  
    };  
} D3D12XBOX_SHADING_RATE_SETTINGS  
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_TYPE](../enums/d3d12xbox_shading_rate_settings_type.md)  
  
Type of data contained in the union
  
*Combiners*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS](./d3d12xbox_shading_rate_settings.md)  
  
VRS combiners settings
  
*PixelCenterOffsets*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS](../tools\tools-console\pix/pix.md)  
  
Pixel center offset settings
  
*HTileMode*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_HTILE_MODE](./d3d12xbox_shading_rate_settings.md)  
  
HTile mode settings (screenspace mask)
  
*CMaskVrsHintMode*  
Type: [D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE](./d3d12xbox_shading_rate_settings_cmask_vrs_hint_mode.md)  
  
CMask VRS-Hint settings
  
## Remarks  
  
See the fields descriptions
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  


