---
author: sdgmiller
title: "D3D12XBOX_TEXTURE_MIP_FILTER (Xbox One family)"
description: "Specifies the texture MIP filtering that will be used in a sampler description."
kindex: D3D12XBOX_TEXTURE_MIP_FILTER
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_TEXTURE_MIP_FILTER (Xbox One family)  

Specifies the texture MIP filtering that will be used in a sampler description.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_TEXTURE_MIP_FILTER  : UINT  
{  
    D3D12XBOX_TEXTURE_MIP_FILTER_NONE = 0,  
    D3D12XBOX_TEXTURE_MIP_FILTER_POINT = 1,  
    D3D12XBOX_TEXTURE_MIP_FILTER_LINEAR = 2,  
} D3D12XBOX_TEXTURE_MIP_FILTER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_TEXTURE_MIP_FILTER_NONE | No MIP filtering. |  
| D3D12XBOX_TEXTURE_MIP_FILTER_POINT | Point MIP filtering. |  
| D3D12XBOX_TEXTURE_MIP_FILTER_LINEAR | Bilinear MIP filtering. |  
  
## Remarks  
  
[D3D12XBOX_SAMPLER_DESC](../structs/d3d12xbox_sampler_desc.md) uses this enumeration.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

