---
author: sdgmiller
title: "D3D12XBOX_TEXTURE_FILTER_MODE (Xbox One family)"
description: "Specifies the texture filter mode to use in a sampler description."
kindex: D3D12XBOX_TEXTURE_FILTER_MODE
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_TEXTURE_FILTER_MODE (Xbox One family)  

Specifies the texture filter mode to use in a sampler description.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_TEXTURE_FILTER_MODE  : UINT  
{  
    D3D12XBOX_TEXTURE_FILTER_MODE_LERP = 0,  
    D3D12XBOX_TEXTURE_FILTER_MODE_MIN = 1,  
    D3D12XBOX_TEXTURE_FILTER_MODE_MAX = 2,  
} D3D12XBOX_TEXTURE_FILTER_MODE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_TEXTURE_FILTER_MODE_LERP | Lerp filtering mode. |  
| D3D12XBOX_TEXTURE_FILTER_MODE_MIN | Minimum filtering mode. |  
| D3D12XBOX_TEXTURE_FILTER_MODE_MAX | Maximum filtering mode. |  
  
## Remarks  
  
This enum is used by the **D3D12XBOX_SAMPLER_DESC** structure.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

