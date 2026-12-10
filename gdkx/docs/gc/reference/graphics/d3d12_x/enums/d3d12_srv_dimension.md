---
author: sdgmiller
title: "D3D12_SRV_DIMENSION (Xbox One family)"
description: "Identifies the type of the resource that will be viewed as a shader resource."
kindex: D3D12_SRV_DIMENSION
ms.author: mattbron
ms.topic: reference
edited: 07/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_SRV_DIMENSION (Xbox One family)  

Identifies the type of the resource that will be viewed as a shader resource.  

## Syntax  
  
```cpp
typedef enum D3D12_SRV_DIMENSION    
{  
    D3D12_SRV_DIMENSION_UNKNOWN = 0,  
    D3D12_SRV_DIMENSION_BUFFER = 1,  
    D3D12_SRV_DIMENSION_TEXTURE1D = 2,  
    D3D12_SRV_DIMENSION_TEXTURE1DARRAY = 3,  
    D3D12_SRV_DIMENSION_TEXTURE2D = 4,  
    D3D12_SRV_DIMENSION_TEXTURE2DARRAY = 5,  
    D3D12_SRV_DIMENSION_TEXTURE2DMS = 6,  
    D3D12_SRV_DIMENSION_TEXTURE2DMSARRAY = 7,  
    D3D12_SRV_DIMENSION_TEXTURE3D = 8,  
    D3D12_SRV_DIMENSION_TEXTURECUBE = 9,  
    D3D12_SRV_DIMENSION_TEXTURECUBEARRAY = 10  
} D3D12_SRV_DIMENSION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_SRV_DIMENSION_UNKNOWN | The type is unknown. |  
| D3D12_SRV_DIMENSION_BUFFER | The resource is a buffer. |  
| D3D12_SRV_DIMENSION_TEXTURE1D | The resource is a 1D texture. |  
| D3D12_SRV_DIMENSION_TEXTURE1DARRAY | The resource is an array of 1D textures. |  
| D3D12_SRV_DIMENSION_TEXTURE2D | The resource is a 2D texture. |  
| D3D12_SRV_DIMENSION_TEXTURE2DARRAY | The resource is an array of 2D textures. |  
| D3D12_SRV_DIMENSION_TEXTURE2DMS | The resource is a multisampling 2D texture. |  
| D3D12_SRV_DIMENSION_TEXTURE2DMSARRAY | The resource is an array of multisampling 2D textures. |  
| D3D12_SRV_DIMENSION_TEXTURE3D | The resource is a 3D texture. |  
| D3D12_SRV_DIMENSION_TEXTURECUBE | The resource is a cube texture. |  
| D3D12_SRV_DIMENSION_TEXTURECUBEARRAY | The resource is an array of cube textures. |  
  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

