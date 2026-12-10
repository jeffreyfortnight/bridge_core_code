---
author: sdgmiller
title: "D3D12_FILTER_TYPE"
description: "Specifies the type of magnification or minification sampler filters."
kindex: D3D12_FILTER_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_filter_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FILTER_TYPE


Specifies the type of magnification or minification sampler filters.



## Syntax

```cpp
typedef enum D3D12_FILTER_TYPE
{
    D3D12_FILTER_TYPE_POINT = 0,
    D3D12_FILTER_TYPE_LINEAR = 1
} D3D12_FILTER_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FILTER_TYPE_POINT | Point filtering is used as a texture magnification or minification filter. The texel with coordinates nearest to the desired pixel value is used. The texture filter to be used between mipmap levels is nearest-point mipmap filtering. The rasterizer uses the color from the texel of the nearest mipmap texture.  |
| D3D12_FILTER_TYPE_LINEAR | Bilinear interpolation filtering is used as a texture magnification or minification filter. A weighted average of a 2 x 2 area of texels surrounding the desired pixel is used. The texture filter to use between mipmap levels is trilinear mipmap interpolation. The rasterizer linearly interpolates pixel color, using the texels of the two nearest mipmap textures.  |

## Remarks

This enum is used by the [D3D12_SAMPLER_DESC](../structs/d3d12_sampler_desc_public.md) structure. Also, refer to the remarks for [D3D12_FILTER](./d3d12_filter_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)

