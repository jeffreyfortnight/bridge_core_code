---
author: sdgmiller
title: "D3D12XBOX_MSAA_CENTROID_PRIORITIES (Xbox One family)"
description: "Describes multisampling antialiasing centroid priorities."
kindex: D3D12XBOX_MSAA_CENTROID_PRIORITIES
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_MSAA_CENTROID_PRIORITIES (Xbox One family)  

Describes multisampling antialiasing centroid priorities.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_MSAA_CENTROID_PRIORITIES {  
    UINT8 Values[16];  
} D3D12XBOX_MSAA_CENTROID_PRIORITIES  
```
  
### Members  
  
*Values*  
Type: UINT8[16]  
  
Centroid priorities as an array of 16 bytes.  

Similar to Direct3D 11, this array contains centroid priorities for each sample. Each entry is a 4-bit unsigned integer that specifies the index of a sample. Sample indices should be sorted from the sample location closest to the pixel center, to the sample location farthest from the pixel center.  
  

## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

