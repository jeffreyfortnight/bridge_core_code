---
author: sdgmiller
title: "D3D12_MIP_REGION (Xbox Series consoles)"
description: "A structure that defines the dimensions represented by one feedback texel in a feedback resource."
kindex: D3D12_MIP_REGION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_MIP_REGION (Xbox Series consoles)  

A structure that defines the dimensions represented by one feedback texel in a feedback resource. 

## Syntax  
  
```cpp
typedef struct D3D12_MIP_REGION {  
    UINT Width;  
    UINT Height;  
    UINT Depth;  
} D3D12_MIP_REGION  
```
  
### Members  
  
*Width*  
Type: UINT  
  
Width of the region in pixels.
  
*Height*  
Type: UINT  
  
Height of the region in pixels.

*Depth*  
Type: UINT  
  
Depth of the region in pixels.
    
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Sampler Feedback Direct3D 12 API overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/sfs/sf-api-design)

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

