---
author: sdgmiller
title: "D3D12_FILL_MODE"
description: "Specifies the fill mode to use when rendering triangles."
kindex: D3D12_FILL_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_fill_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FILL_MODE


Specifies the fill mode to use when rendering triangles.



## Syntax

```cpp
typedef enum D3D12_FILL_MODE
{
    D3D12_FILL_MODE_WIREFRAME = 2,
    D3D12_FILL_MODE_SOLID = 3
} D3D12_FILL_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FILL_MODE_WIREFRAME | Draw lines connecting the vertices. Adjacent vertices are not drawn.  |
| D3D12_FILL_MODE_SOLID | Fill the triangles formed by the vertices. Adjacent vertices are not drawn.  |

## Remarks

Fill mode is specified in a [D3D12_RASTERIZER_DESC](../structs/d3d12_rasterizer_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RASTERIZER_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-rasterizer-desc)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
