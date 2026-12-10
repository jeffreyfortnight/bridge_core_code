---
author: sdgmiller
title: "D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC (Xbox One family)"
description: "Descriptor for an unordered access view (UAV)."
kindex: D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC (Xbox One family)  

Descriptor for an unordered access view (UAV).  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC {  
    DXGI_FORMAT Format;  
    D3D12_UAV_DIMENSION ViewDimension;  
    union  
    {  
        D3D12_BUFFER_UAV Buffer;  
        D3D12_TEX1D_UAV Texture1D;  
        D3D12_TEX1D_ARRAY_UAV Texture1DArray;  
        D3D12_TEX2D_UAV Texture2D;  
        D3D12_TEX2D_ARRAY_UAV Texture2DArray;  
        D3D12_TEX3D_UAV Texture3D;  
    };  
    D3D12_GPU_VIRTUAL_ADDRESS ResourceLocation;  
    D3D12_GPU_VIRTUAL_ADDRESS CounterResourceLocation;  
    UINT MemoryType;  
} D3D12XBOX_UNORDERED_ACCESS_VIEW_DESC  
```
  
### Members  
  
*Format*  
Type: DXGI_FORMAT  
  
The format as a DXGI_FORMAT enumeration constant.  
  
*ViewDimension*  
Type: [D3D12_UAV_DIMENSION](https://learn.microsoft.com/windows/desktop/api/d3d12/ne-d3d12-d3d12_uav_dimension)  
  
The dimension of the view as a D3D12_UAV_DIMENSION enumeration constant.  
  
*Buffer*  
Type: [D3D12_BUFFER_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_buffer_uav)  
  
The buffer as a D3D12_BUFFER_UAV structure.  
  
*Texture1D*  
Type: [D3D12_TEX1D_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex1d_uav)  
  
The 1D texture as a D3D12_TEX1D_UAV structure.  
  
*Texture1DArray*  
Type: [D3D12_TEX1D_ARRAY_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex1d_array_uav)  
  
Texture 1D array as a D3D12_TEX1D_ARRAY_UAV structure.  
  
*Texture2D*  
Type: [D3D12_TEX2D_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2d_uav)  
  
The 2D texture as a D3D12_TEX2D_UAV structure.  
  
*Texture2DArray*  
Type: [D3D12_TEX2D_ARRAY_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex2d_array_uav)  
  
Texture 2D array, as a D3D12_TEX2D_ARRAY_UAV structure.  
  
*Texture3D*  
Type: [D3D12_TEX3D_UAV](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tex3d_uav)  
  
The 3D texture as a D3D12_TEX3D_UAV structure.  
  
*ResourceLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
A resource's location as a D3D12_GPU_VIRTUAL_ADDRESS (a UINT64).  
  
*CounterResourceLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The counter resource's location as a D3D12_GPU_VIRTUAL_ADDRESS.  
  
*MemoryType*  
Type: UINT  
  
The memory type. Reserved; use zero.  
  
## Remarks  
  
This structure is used by [ID3D12Device::CreatePlacedUnorderedAccessViewX](../interfaces/id3d12device/methods/id3d12device_createplacedunorderedaccessviewx.md) and [ID3D12Device::CreatePlacedRawUnorderedAccessViewX](../interfaces/id3d12device/methods/id3d12device_createplacedrawunorderedaccessviewx.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

