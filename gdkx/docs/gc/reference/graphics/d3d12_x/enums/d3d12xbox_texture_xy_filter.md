---
author: sdgmiller
title: "D3D12XBOX_TEXTURE_XY_FILTER (Xbox One family)"
description: "Specifies the XY texture filtering to use in a sampler description."
kindex: D3D12XBOX_TEXTURE_XY_FILTER
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_TEXTURE_XY_FILTER (Xbox One family)  

Specifies the XY texture filtering to use in a sampler description.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_TEXTURE_XY_FILTER  : UINT  
{  
    D3D12XBOX_TEXTURE_XY_FILTER_POINT = 0,  
    D3D12XBOX_TEXTURE_XY_FILTER_BILINEAR = 1,  
    D3D12XBOX_TEXTURE_XY_FILTER_ANISO_POINT = 2,  
    D3D12XBOX_TEXTURE_XY_FILTER_ANISO_BILINEAR = 3,  
} D3D12XBOX_TEXTURE_XY_FILTER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_TEXTURE_XY_FILTER_POINT | Sets point filtering. |  
| D3D12XBOX_TEXTURE_XY_FILTER_BILINEAR | Sets bilinear filtering. |  
| D3D12XBOX_TEXTURE_XY_FILTER_ANISO_POINT | Sets anisotropic point filtering. |  
| D3D12XBOX_TEXTURE_XY_FILTER_ANISO_BILINEAR | Sets anisotropic bilinear filtering. |  
  
## Remarks  
  
[D3D12XBOX_SAMPLER_DESC](../structs/d3d12xbox_sampler_desc.md) uses this enumeration.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

