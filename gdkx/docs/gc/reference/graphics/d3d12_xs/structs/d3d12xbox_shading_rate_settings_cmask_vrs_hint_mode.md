---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE (Xbox Series consoles)"
description: "Contains per-RTV enable bit for VRS-Hint.  "
kindex: D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE (Xbox Series consoles)  

Contains per-RTV enable bit for VRS-Hint.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE {  
    UINT NumRTVs;  
    BYTE VrsRateHintEnable[8];  
} D3D12XBOX_SHADING_RATE_SETTINGS_CMASK_VRS_HINT_MODE  
```
  
### Members  
  
*NumRTVs*  
Type: UINT  
  
How many consequtive RTVS to look at
  
*VrsRateHintEnable*  
Type: BYTE[8]  
  
Enable/disable VRS-Hint bit for the CMask of that RTV
  
## Remarks  

Before using the [RSSetShadingRateX](../interfaces/ID3D12GraphicsCommandList5/methods/id3d12graphicscommandlist5_rssetshadingratex.md) 
function with this structure, you must set the render target views you wish to 
override.

The function overrides the CB_COLOR*_ATTRIB3.VRS_RATE_HINT_ENABLE field of each 
target. The driver doesn't shadow this state so the setting is reset each time 
a render target is set.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[Cmask decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/overviews/cmask-decoding)

