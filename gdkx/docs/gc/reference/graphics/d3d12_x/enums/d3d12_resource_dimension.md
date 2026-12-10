---
author: sdgmiller
title: "D3D12_RESOURCE_DIMENSION (Xbox One family)"
description: "Identifies the type of the resource being used."
kindex: D3D12_RESOURCE_DIMENSION
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_RESOURCE_DIMENSION (Xbox One family)  

Identifies the type of the resource being used.  

## Syntax  
  
```cpp
typedef enum D3D12_RESOURCE_DIMENSION    
{  
    D3D12_RESOURCE_DIMENSION_UNKNOWN = 0,  
    D3D12_RESOURCE_DIMENSION_BUFFER = 1,  
    D3D12_RESOURCE_DIMENSION_TEXTURE1D = 2,  
    D3D12_RESOURCE_DIMENSION_TEXTURE2D = 3,  
    D3D12_RESOURCE_DIMENSION_TEXTURE3D = 4,  
} D3D12_RESOURCE_DIMENSION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_DIMENSION_UNKNOWN | Resource is of an unknown type. |  
| D3D12_RESOURCE_DIMENSION_BUFFER | Resource is a buffer. |  
| D3D12_RESOURCE_DIMENSION_TEXTURE1D | Resource is a 1D texture. |  
| D3D12_RESOURCE_DIMENSION_TEXTURE2D | Resource is a 2D texture. |  
| D3D12_RESOURCE_DIMENSION_TEXTURE3D | Resource is a 3D texture. |  
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

