---
author: sdgmiller
title: "D3D12_TEX2D_ARRAY_RTV"
description: "Describes the subresources from an array of 2D textures to use in a render-target view. (D3D12_TEX2D_ARRAY_RTV)"
kindex: D3D12_TEX2D_ARRAY_RTV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2d_array_rtv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2D_ARRAY_RTV


Describes the subresources from an array of 2D textures to use in a render-target view.



## Syntax

```cpp
typedef struct D3D12_TEX2D_ARRAY_RTV
{
    UINT MipSlice;
    UINT FirstArraySlice;
    UINT ArraySize;
    UINT PlaneSlice;
} D3D12_TEX2D_ARRAY_RTV
```

### Members
*MipSlice*  
Type: UINT

The index of the mipmap level to use mip slice.


*FirstArraySlice*  
Type: UINT

The index of the first texture to use in an array of textures.


*ArraySize*  
Type: UINT

Number of textures in the array to use in the render target view, starting from <b>FirstArraySlice</b>.


*PlaneSlice*  
Type: UINT

The index (plane slice number) of the plane to use in an array of textures.


## Remarks

Use this structure with a [D3D12_RENDER_TARGET_VIEW_DESC](./d3d12_render_target_view_desc_public.md) structure to view the resource as an array of 2D textures.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

