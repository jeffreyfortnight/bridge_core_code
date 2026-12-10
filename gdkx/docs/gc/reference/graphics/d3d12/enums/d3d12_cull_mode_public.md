---
author: sdgmiller
title: "D3D12_CULL_MODE"
description: "Specifies triangles facing a particular direction are not drawn."
kindex: D3D12_CULL_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_cull_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CULL_MODE


Specifies triangles facing a particular direction are not drawn.



## Syntax

```cpp
typedef enum D3D12_CULL_MODE
{
    D3D12_CULL_MODE_NONE = 1,
    D3D12_CULL_MODE_FRONT = 2,
    D3D12_CULL_MODE_BACK = 3
} D3D12_CULL_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CULL_MODE_NONE | Always draw all triangles.  |
| D3D12_CULL_MODE_FRONT | Do not draw triangles that are front-facing.  |
| D3D12_CULL_MODE_BACK | Do not draw triangles that are back-facing.  |

## Remarks

Cull mode is specified in a [D3D12_RASTERIZER_DESC](../structs/d3d12_rasterizer_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RASTERIZER_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-rasterizer-desc)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
