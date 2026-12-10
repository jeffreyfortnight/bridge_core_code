---
author: sdgmiller
title: "D3D12_CONSERVATIVE_RASTERIZATION_MODE"
description: "Identifies whether conservative rasterization is on or off. (D3D12_CONSERVATIVE_RASTERIZATION_MODE)"
kindex: D3D12_CONSERVATIVE_RASTERIZATION_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_conservative_rasterization_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CONSERVATIVE_RASTERIZATION_MODE


Identifies whether conservative rasterization is on or off.



## Syntax

```cpp
typedef enum D3D12_CONSERVATIVE_RASTERIZATION_MODE
{
    D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF = 0,
    D3D12_CONSERVATIVE_RASTERIZATION_MODE_ON = 1
} D3D12_CONSERVATIVE_RASTERIZATION_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF | Conservative rasterization is off.  |
| D3D12_CONSERVATIVE_RASTERIZATION_MODE_ON | Conservative rasterization is on.  |

## Remarks

This enum is used by the [D3D12_RASTERIZER_DESC](../structs/d3d12_rasterizer_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Conservative Rasterization](https://learn.microsoft.com/windows/desktop/direct3d12/conservative-rasterization)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[D3D12_CONSERVATIVE_RASTERIZATION_TIER](./d3d12_conservative_rasterization_tier_public.md)

