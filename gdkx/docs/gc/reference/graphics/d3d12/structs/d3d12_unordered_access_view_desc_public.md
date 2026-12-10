---
author: sdgmiller
title: "D3D12_UNORDERED_ACCESS_VIEW_DESC"
description: "Describes the subresources from a resource that are accessible by using an unordered-access view."
kindex: D3D12_UNORDERED_ACCESS_VIEW_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_unordered_access_view_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_UNORDERED_ACCESS_VIEW_DESC


Describes the subresources from a resource that are accessible by using an unordered-access view.



## Syntax

```cpp
typedef struct D3D12_UNORDERED_ACCESS_VIEW_DESC
{
    DXGI_FORMAT Format;
    D3D12_UAV_DIMENSION ViewDimension;
    D3D12_BUFFER_UAV Buffer;
    D3D12_TEX1D_UAV Texture1D;
    D3D12_TEX1D_ARRAY_UAV Texture1DArray;
    D3D12_TEX2D_UAV Texture2D;
    D3D12_TEX2D_ARRAY_UAV Texture2DArray;
    D3D12_TEX3D_UAV Texture3D;
} D3D12_UNORDERED_ACCESS_VIEW_DESC
```

### Members
*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value that specifies the viewing format.


*ViewDimension*  
Type: D3D12_UAV_DIMENSION

A [D3D12_UAV_DIMENSION](../enums/d3d12_uav_dimension_public.md)-typed value that specifies the resource type of the view. This type specifies how the resource will be accessed. This member also determines which _UAV to use in the union below.


*Buffer*  
Type: D3D12_BUFFER_UAV

A [D3D12_BUFFER_UAV](./d3d12_buffer_uav_public.md) structure that specifies which buffer elements can be accessed.


*Texture1D*  
Type: D3D12_TEX1D_UAV

A [D3D12_TEX1D_UAV](./d3d12_tex1d_uav_public.md) structure that specifies the subresources in a 1D texture that can be accessed.


*Texture1DArray*  
Type: D3D12_TEX1D_ARRAY_UAV

A [D3D12_TEX1D_ARRAY_UAV](./d3d12_tex1d_array_uav_public.md) structure that specifies the subresources in a 1D texture array that can be accessed.


*Texture2D*  
Type: D3D12_TEX2D_UAV

A [D3D12_TEX2D_UAV](./d3d12_tex2d_uav_public.md) structure that specifies the subresources in a 2D texture that can be accessed.


*Texture2DArray*  
Type: D3D12_TEX2D_ARRAY_UAV

A [D3D12_TEX2D_ARRAY_UAV](./d3d12_tex2d_array_uav_public.md) structure that specifies the subresources in a 2D texture array that can be accessed.


*Texture3D*  
Type: D3D12_TEX3D_UAV

A [D3D12_TEX3D_UAV](./d3d12_tex3d_uav_public.md) structure that specifies subresources in a 3D texture that can be accessed.


## Remarks

Pass an unordered-access-view description into [ID3D12Device::CreateUnorderedAccessView](../interfaces/id3d12device/methods/id3d12device_createunorderedaccessview_public.md) to create a view.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

