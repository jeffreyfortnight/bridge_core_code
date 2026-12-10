---
author: sdgmiller
title: "D3D12_BUFFER_UAV_FLAGS (Xbox One family)"
description: "Identifies unordered-access view options for a buffer resource."
kindex: D3D12_BUFFER_UAV_FLAGS
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_BUFFER_UAV_FLAGS (Xbox One family)  

Identifies unordered-access view options for a buffer resource.    

## Syntax  
  
```cpp
typedef enum D3D12_BUFFER_UAV_FLAGS    
{  
    D3D12_BUFFER_UAV_FLAG_NONE = 0x0,  
    D3D12_BUFFER_UAV_FLAG_RAW = 0x1,  
    D3D12XBOX_BUFFER_UAV_FLAG_STRIDED_TYPED = 0x2  
} D3D12_BUFFER_UAV_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_BUFFER_UAV_FLAG_NONE | Indicates a default view.   |  
| D3D12_BUFFER_UAV_FLAG_RAW | Resource contains raw, unstructured data. Requires the UAV format to be DXGI_FORMAT_R32_TYPELESS. For more info about raw viewing of buffers, see [Raw Views of Buffers](https://learn.microsoft.com/windows/desktop/direct3d11/overviews-direct3d-11-resources-intro).   |  
| D3D12XBOX_BUFFER_UAV_FLAG_STRIDED_TYPED |  Enables strided buffers i.e. the distance between two elements is larger than the size of single element. NumElements becomes offset in bytes, StructureByteStride is allowed with a known format.   |  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported Platforms**: Xbox One family
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  
  

