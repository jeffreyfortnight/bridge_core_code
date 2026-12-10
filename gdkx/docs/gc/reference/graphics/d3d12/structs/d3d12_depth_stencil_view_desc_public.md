---
author: sdgmiller
title: "D3D12_DEPTH_STENCIL_VIEW_DESC"
description: "Describes the subresources of a texture that are accessible from a depth-stencil view."
kindex: D3D12_DEPTH_STENCIL_VIEW_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_depth_stencil_view_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEPTH_STENCIL_VIEW_DESC


Describes the subresources of a texture that are accessible from a depth-stencil view.



## Syntax

```cpp
typedef struct D3D12_DEPTH_STENCIL_VIEW_DESC
{
    DXGI_FORMAT Format;
    D3D12_DSV_DIMENSION ViewDimension;
    D3D12_DSV_FLAGS Flags;
    D3D12_TEX1D_DSV Texture1D;
    D3D12_TEX1D_ARRAY_DSV Texture1DArray;
    D3D12_TEX2D_DSV Texture2D;
    D3D12_TEX2D_ARRAY_DSV Texture2DArray;
    D3D12_TEX2DMS_DSV Texture2DMS;
    D3D12_TEX2DMS_ARRAY_DSV Texture2DMSArray;
} D3D12_DEPTH_STENCIL_VIEW_DESC
```

### Members
*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value that specifies the viewing format.  For allowable formats, see Remarks.


*ViewDimension*  
Type: D3D12_DSV_DIMENSION

A [D3D12_DSV_DIMENSION](../enums/d3d12_dsv_dimension_public.md)-typed value that specifies how the depth-stencil resource will be accessed. This member also determines which _DSV to use in the following union.


*Flags*  
Type: D3D12_DSV_FLAGS

A combination of [D3D12_DSV_FLAGS](../enums/d3d12_dsv_flags_public.md) enumeration constants that are combined by using a bitwise OR operation.
The resulting value specifies whether the texture is read only.
Pass 0 to specify that it isn't read only; otherwise, pass one or more of the members of the <b>D3D12_DSV_FLAGS</b> enumerated type.


*Texture1D*  
Type: D3D12_TEX1D_DSV

A [D3D12_TEX1D_DSV](./d3d12_tex1d_dsv_public.md) structure that specifies a 1D texture subresource.


*Texture1DArray*  
Type: D3D12_TEX1D_ARRAY_DSV

A [D3D12_TEX1D_ARRAY_DSV](./d3d12_tex1d_array_dsv_public.md) structure that specifies an array of 1D texture subresources.


*Texture2D*  
Type: D3D12_TEX2D_DSV

A [D3D12_TEX2D_DSV](./d3d12_tex2d_dsv_public.md) structure that specifies a 2D texture subresource.


*Texture2DArray*  
Type: D3D12_TEX2D_ARRAY_DSV

A [D3D12_TEX2D_ARRAY_DSV](./d3d12_tex2d_array_dsv_public.md) structure that specifies an array of 2D texture subresources.


*Texture2DMS*  
Type: D3D12_TEX2DMS_DSV

A [D3D12_TEX2DMS_DSV](./d3d12_tex2dms_dsv_public.md) structure that specifies a multisampled 2D texture.


*Texture2DMSArray*  
Type: D3D12_TEX2DMS_ARRAY_DSV

A [D3D12_TEX2DMS_ARRAY_DSV](./d3d12_tex2dms_array_dsv_public.md) structure that specifies an array of multisampled 2D textures.


## Remarks

These are valid formats for a depth-stencil view:


<ul>
<li>DXGI_FORMAT_D16_UNORM</li>
<li>DXGI_FORMAT_D24_UNORM_S8_UINT</li>
<li>DXGI_FORMAT_D32_FLOAT</li>
<li>DXGI_FORMAT_D32_FLOAT_S8X24_UINT</li>
<li>DXGI_FORMAT_UNKNOWN</li>
</ul>
A depth-stencil view can't use a typeless format.  If the format chosen is DXGI_FORMAT_UNKNOWN, the format of the parent resource is used.


Pass a depth-stencil-view description into [ID3D12Device::CreateDepthStencilView](../interfaces/id3d12device/methods/id3d12device_createdepthstencilview_public.md) to create a depth-stencil view.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

