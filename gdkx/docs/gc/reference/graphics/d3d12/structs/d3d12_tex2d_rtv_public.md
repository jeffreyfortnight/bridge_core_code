---
author: sdgmiller
title: "D3D12_TEX2D_RTV"
description: "Describes the subresource from a 2D texture to use in a render-target view. (D3D12_TEX2D_RTV)"
kindex: D3D12_TEX2D_RTV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2d_rtv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2D_RTV


Describes the subresource from a 2D texture to use in a render-target view.



## Syntax

```cpp
typedef struct D3D12_TEX2D_RTV
{
    UINT MipSlice;
    UINT PlaneSlice;
} D3D12_TEX2D_RTV
```

### Members
*MipSlice*  
Type: UINT

The index of the mipmap level to use.


*PlaneSlice*  
Type: UINT

The index (plane slice number) of the plane to use in the texture.


## Remarks

Use this structure with a [D3D12_RENDER_TARGET_VIEW_DESC](./d3d12_render_target_view_desc_public.md) structure to view the resource as a 2D texture.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

