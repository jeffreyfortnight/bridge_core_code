---
author: sdgmiller
title: "D3D12_RENDER_TARGET_VIEW_DESC"
description: "Describes the subresources from a resource that are accessible by using a render-target view."
kindex: D3D12_RENDER_TARGET_VIEW_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_target_view_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_TARGET_VIEW_DESC


Describes the subresources from a resource that are accessible by using a render-target view.



## Syntax

```cpp
typedef struct D3D12_RENDER_TARGET_VIEW_DESC
{
    DXGI_FORMAT Format;
    D3D12_RTV_DIMENSION ViewDimension;
    D3D12_BUFFER_RTV Buffer;
    D3D12_TEX1D_RTV Texture1D;
    D3D12_TEX1D_ARRAY_RTV Texture1DArray;
    D3D12_TEX2D_RTV Texture2D;
    D3D12_TEX2D_ARRAY_RTV Texture2DArray;
    D3D12_TEX2DMS_RTV Texture2DMS;
    D3D12_TEX2DMS_ARRAY_RTV Texture2DMSArray;
    D3D12_TEX3D_RTV Texture3D;
} D3D12_RENDER_TARGET_VIEW_DESC
```

### Members
*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value that specifies the viewing format.


*ViewDimension*  
Type: D3D12_RTV_DIMENSION

A [D3D12_RTV_DIMENSION](../enums/d3d12_rtv_dimension_public.md)-typed value that specifies how the render-target resource will be accessed. This type specifies how the resource will be accessed. This member also determines which _RTV to use in the following union.


*Buffer*  
Type: D3D12_BUFFER_RTV

A [D3D12_BUFFER_RTV](./d3d12_buffer_rtv_public.md) structure that specifies which buffer elements can be accessed.


*Texture1D*  
Type: D3D12_TEX1D_RTV

A [D3D12_TEX1D_RTV](./d3d12_tex1d_rtv_public.md) structure that specifies the subresources in a 1D texture that can be accessed.


*Texture1DArray*  
Type: D3D12_TEX1D_ARRAY_RTV

A [D3D12_TEX1D_ARRAY_RTV](./d3d12_tex1d_array_rtv_public.md) structure that specifies the subresources in a 1D texture array that can be accessed.


*Texture2D*  
Type: D3D12_TEX2D_RTV

A [D3D12_TEX2D_RTV](./d3d12_tex2d_rtv_public.md) structure that specifies the subresources in a 2D texture that can be accessed.


*Texture2DArray*  
Type: D3D12_TEX2D_ARRAY_RTV

A [D3D12_TEX2D_ARRAY_RTV](./d3d12_tex2d_array_rtv_public.md) structure that specifies the subresources in a 2D texture array that can be accessed.


*Texture2DMS*  
Type: D3D12_TEX2DMS_RTV

A [D3D12_TEX2DMS_RTV](./d3d12_tex2dms_rtv_public.md) structure that specifies a single subresource because a multisampled 2D texture only contains one subresource.


*Texture2DMSArray*  
Type: D3D12_TEX2DMS_ARRAY_RTV

A [D3D12_TEX2DMS_ARRAY_RTV](./d3d12_tex2dms_array_rtv_public.md) structure that specifies the subresources in a multisampled 2D texture array that can be accessed.


*Texture3D*  
Type: D3D12_TEX3D_RTV

A [D3D12_TEX3D_RTV](./d3d12_tex3d_rtv_public.md) structure that specifies subresources in a 3D texture that can be accessed.


## Remarks

Pass a render-target-view description into [ID3D12Device::CreateRenderTargetView](../interfaces/id3d12device/methods/id3d12device_createrendertargetview_public.md) to create a render-target view.

A render-target view can't use the following formats:

<ul>
<li>Any typeless format.</li>
<li>DXGI_FORMAT_R32G32B32 if the view will be used to bind a buffer (vertex, index, constant, or stream-output).</li>
</ul>
If the format is set to DXGI_FORMAT_UNKNOWN, then the format of the resource that the view binds to the pipeline will be used.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

