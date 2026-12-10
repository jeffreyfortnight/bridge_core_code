---
author: sdgmiller
title: "DXGIX_PRESENTARRAY_PARAMETERS (Xbox Series consoles)"
description: "DXGI Present Array parameters.  "
kindex: DXGIX_PRESENTARRAY_PARAMETERS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIX_PRESENTARRAY_PARAMETERS (Xbox Series consoles)  

DXGI Present Array parameters.    

## Syntax  
  
```cpp
typedef struct DXGIX_PRESENTARRAY_PARAMETERS {  
    BOOL Disable;  
    BOOL UsePreviousBuffer;  
    D3D11_RECT SourceRect;  
    POINT DestRectUpperLeft;  
    FLOAT ScaleFactorVert;  
    FLOAT ScaleFactorHorz;  
    VOID* Cookie;  
    UINT Flags;  
} DXGIX_PRESENTARRAY_PARAMETERS  
```
  
### Members  
  
*Disable*  
Type: BOOL  
  
Depricated.  See Remarks.  
  
*UsePreviousBuffer*  
Type: BOOL  
  
Depricated.  See Remarks.  
  
*SourceRect*  
Type: D3D11_RECT  
  
Depricated.  See Remarks.  
  
*DestRectUpperLeft*  
Type: POINT  
  
Depricated.  See Remarks.  
  
*ScaleFactorVert*  
Type: FLOAT  
  
Depricated.  See Remarks.  
  
*ScaleFactorHorz*  
Type: FLOAT  
  
Depricated.  See Remarks.  
  
*Cookie*  
Type: VOID*  
  
Depricated.  See Remarks.  
  
*Flags*  
Type: UINT  
  
Depricated.  See Remarks.  
  
## Remarks  

This is depricated and should be replaced with [D3D12XBOX_PRESENT_PLANE_PARAMETERS](../../d3d12_x/structs/d3d12xbox_present_plane_parameters.md).
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

