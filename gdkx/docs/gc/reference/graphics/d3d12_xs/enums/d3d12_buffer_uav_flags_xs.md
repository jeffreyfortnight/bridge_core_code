---
author: sdgmiller
title: "D3D12_BUFFER_UAV_FLAGS (Xbox Series consoles)"
description: "Values that identify view options for the buffer resource to use in an unordered-access view."
kindex: D3D12_BUFFER_UAV_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_BUFFER_UAV_FLAGS (Xbox Series consoles)  

Values that identify view options for the buffer resource to use in an unordered-access view.    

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
| D3D12XBOX_BUFFER_UAV_FLAG_STRIDED_TYPED | View the buffer as strided and typed, in which the value of `NumElements` is an offset in bytes and a value is allowed for `StructureByteStride` with a known format. |  

## Remarks  
  
D3D12_BUFFER_UAV_FLAGS-typed values are specified in the `Flags` member of the [D3D12_BUFFER_UAV](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_buffer_uav) structure.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_x](../../d3d12_x/d3d12_x_members.md)  
  
  
