---
author: sdgmiller
title: "D3D12_STATIC_BORDER_COLOR"
description: "Specifies the border color for a static sampler."
kindex: D3D12_STATIC_BORDER_COLOR
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_static_border_color.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATIC_BORDER_COLOR


Specifies the border color for a static sampler.



## Syntax

```cpp
typedef enum D3D12_STATIC_BORDER_COLOR
{
    D3D12_STATIC_BORDER_COLOR_TRANSPARENT_BLACK = 0,
    D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK = 0,
    D3D12_STATIC_BORDER_COLOR_OPAQUE_WHITE = 0
} D3D12_STATIC_BORDER_COLOR
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_STATIC_BORDER_COLOR_TRANSPARENT_BLACK | Indicates black, with the alpha component as fully transparent.  |
| D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK | Indicates black, with the alpha component as fully opaque.  |
| D3D12_STATIC_BORDER_COLOR_OPAQUE_WHITE | Indicates white, with the alpha component as fully opaque.  |

## Remarks

This enum is used by the [D3D12_STATIC_SAMPLER_DESC](../structs/d3d12_static_sampler_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
