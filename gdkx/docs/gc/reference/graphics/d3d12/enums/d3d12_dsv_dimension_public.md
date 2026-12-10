---
author: sdgmiller
title: "D3D12_DSV_DIMENSION"
description: "Specifies how to access a resource used in a depth-stencil view. (D3D12_DSV_DIMENSION)"
kindex: D3D12_DSV_DIMENSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_dsv_dimension.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DSV_DIMENSION


Specifies how to access a resource used in a depth-stencil view.



## Syntax

```cpp
typedef enum D3D12_DSV_DIMENSION
{
    D3D12_DSV_DIMENSION_UNKNOWN = 0,
    D3D12_DSV_DIMENSION_TEXTURE1D = 1,
    D3D12_DSV_DIMENSION_TEXTURE1DARRAY = 2,
    D3D12_DSV_DIMENSION_TEXTURE2D = 3,
    D3D12_DSV_DIMENSION_TEXTURE2DARRAY = 4,
    D3D12_DSV_DIMENSION_TEXTURE2DMS = 5,
    D3D12_DSV_DIMENSION_TEXTURE2DMSARRAY = 6
} D3D12_DSV_DIMENSION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DSV_DIMENSION_UNKNOWN | <b>D3D12_DSV_DIMENSION_UNKNOWN</b> is not a valid value for [D3D12_DEPTH_STENCIL_VIEW_DESC](../structs/d3d12_depth_stencil_view_desc_public.md) and is not used.  |
| D3D12_DSV_DIMENSION_TEXTURE1D | The resource will be accessed as a 1D texture.  |
| D3D12_DSV_DIMENSION_TEXTURE1DARRAY | The resource will be accessed as an array of 1D textures.  |
| D3D12_DSV_DIMENSION_TEXTURE2D | The resource will be accessed as a 2D texture.  |
| D3D12_DSV_DIMENSION_TEXTURE2DARRAY | The resource will be accessed as an array of 2D textures.  |
| D3D12_DSV_DIMENSION_TEXTURE2DMS | The resource will be accessed as a 2D texture with multi sampling.  |
| D3D12_DSV_DIMENSION_TEXTURE2DMSARRAY | The resource will be accessed as an array of 2D textures with multi sampling.  |

## Remarks

Specify one of the values in this enumeration in the <b>ViewDimension</b> member of a [D3D12_DEPTH_STENCIL_VIEW_DESC](../structs/d3d12_depth_stencil_view_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
