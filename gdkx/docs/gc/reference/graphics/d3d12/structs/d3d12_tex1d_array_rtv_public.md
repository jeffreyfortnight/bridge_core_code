---
author: sdgmiller
title: "D3D12_TEX1D_ARRAY_RTV"
description: "Describes the subresources from an array of 1D textures to use in a render-target view."
kindex: D3D12_TEX1D_ARRAY_RTV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex1d_array_rtv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX1D_ARRAY_RTV


Describes the subresources from an array of 1D textures to use in a render-target view.



## Syntax

```cpp
typedef struct D3D12_TEX1D_ARRAY_RTV
{
    UINT MipSlice;
    UINT FirstArraySlice;
    UINT ArraySize;
} D3D12_TEX1D_ARRAY_RTV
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

Number of textures to use.


## Remarks

Use this structure with a [D3D12_RENDER_TARGET_VIEW_DESC](./d3d12_render_target_view_desc_public.md) structure to view the resource as an array of 1D textures.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

