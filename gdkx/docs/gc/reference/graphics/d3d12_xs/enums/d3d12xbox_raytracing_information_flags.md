---
author: sdgmiller
title: "D3D12XBOX_RAYTRACING_INFORMATION_FLAGS (Xbox Series consoles)"
description: "Used to retieve information from a State Object"
kindex: D3D12XBOX_RAYTRACING_INFORMATION_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RAYTRACING_INFORMATION_FLAGS (Xbox Series consoles)  

Used to retieve information from a State Object via [GetInformationX](../interfaces/ID3D12StateObjectProperties/methods/id3d12stateobjectproperties_getinformationx.md)    

## Syntax  
  
```cpp
enum D3D12XBOX_RAYTRACING_INFORMATION_FLAGS    
{  
    D3D12XBOX_RAYTRACING_INFORMATION_FLAG_GET_BASE_INFO,  
    D3D12XBOX_RAYTRACING_INFORMATION_FLAG_GET_EXPORT_TABLE  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_RAYTRACING_INFORMATION_FLAG_GET_BASE_INFO | Retrieve basic information about the State Object   |  
| D3D12XBOX_RAYTRACING_INFORMATION_FLAG_GET_EXPORT_TABLE | Retrieve information about the State Object exports in the form of an ID3D10Blob   |  
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported Platforms**: Xbox Series X&#124;S
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  
  

