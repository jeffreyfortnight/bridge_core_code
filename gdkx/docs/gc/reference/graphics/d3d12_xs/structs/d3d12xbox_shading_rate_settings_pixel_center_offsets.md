---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS (Xbox Series consoles)"
description: "Programs coarse pixel center offsets in 1/16 steps using a signed 4 bit value. All coarse pixel shape's centres can be set independently."
kindex: D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS (Xbox Series consoles)  

Programs coarse pixel center offsets in 1/16 steps using a signed 4 bit value. All coarse pixel shape's centres can be set independently.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS {  
    UINT CenterXOffset1x1 : 4;  
    UINT CenterYOffset1x1 : 4;  
    UINT CenterXOffset2x1 : 4;  
    UINT CenterYOffset2x1 : 4;  
    UINT CenterXOffset1x2 : 4;  
    UINT CenterYOffset1x2 : 4;  
    UINT CenterXOffset2x2 : 4;  
    UINT CenterYOffset2x2 : 4;  
} D3D12XBOX_SHADING_RATE_SETTINGS_PIXEL_CENTER_OFFSETS  
```
  
### Members  
  
*CenterXOffset1x1*  
Type: UINT  
  
Pixel center X offset for 1x1 VRS shape
  
*CenterYOffset1x1*  
Type: UINT  
  
Pixel center Y offset for 1x1 VRS shape
  
*CenterXOffset2x1*  
Type: UINT  
  
Pixel center X offset for 2x1 VRS shape
  
*CenterYOffset2x1*  
Type: UINT  
  
Pixel center Y offset for 2x1 VRS shape
  
*CenterXOffset1x2*  
Type: UINT  
  
Pixel center X offset for 1x2 VRS shape
  
*CenterYOffset1x2*  
Type: UINT  
  
Pixel center Y offset for 1x2 VRS shape
  
*CenterXOffset2x2*  
Type: UINT  
  
Pixel center X offset for 2x2 VRS shape
  
*CenterYOffset2x2*  
Type: UINT  
  
Pixel center X offset for 2x2 VRS shape
  
## Remarks  
  
This structure is used with the [RSSetShadingRateX](../interfaces/ID3D12GraphicsCommandList5/methods/id3d12graphicscommandlist5_rssetshadingratex.md) 
function to set the DB_SPI_VRS_CENTER_LOCATION register.

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

