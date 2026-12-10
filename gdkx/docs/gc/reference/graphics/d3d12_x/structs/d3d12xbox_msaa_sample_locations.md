---
author: sdgmiller
title: "D3D12XBOX_MSAA_SAMPLE_LOCATIONS (Xbox One family)"
description: "Describes multisample antialias sample locations."
kindex: D3D12XBOX_MSAA_SAMPLE_LOCATIONS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_MSAA_SAMPLE_LOCATIONS (Xbox One family)  

Describes multisample antialias sample locations.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_MSAA_SAMPLE_LOCATIONS
{
    INT8  TopLeft[16][2];
    INT8  TopRight[16][2];
    INT8  BottomLeft[16][2];
    INT8  BottomRight[16][2];
} D3D12XBOX_MSAA_SAMPLE_LOCATIONS
```
  
### Members  
  
*TopLeft*  
Type: INT8[16][2]  
  
Sample positions for the top-left pixel in the quad.  
  
*TopRight*  
Type: INT8[16][2]  
  
Sample positions for the top-right pixel in the quad.  
  
*BottomLeft*  
Type: INT8[16][2]  
  
Sample positions for the bottom-left pixel in the quad.  
  
*BottomRight*  
Type: INT8[16][2]  
  
Sample positions for the bottom-right pixel in the quad.  
  
## Remarks  
  
Sample positions are stored as one byte per component, X then Y. There are up to 16 possible sample positions per pixel, and they can be set differently for each pixel in a 2x2 quad.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

