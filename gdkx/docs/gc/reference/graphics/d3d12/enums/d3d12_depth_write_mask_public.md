---
author: sdgmiller
title: "D3D12_DEPTH_WRITE_MASK"
description: "Identifies the portion of a depth-stencil buffer for writing depth data."
kindex: D3D12_DEPTH_WRITE_MASK
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_depth_write_mask.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEPTH_WRITE_MASK


Identifies the portion of a depth-stencil buffer for writing depth data.



## Syntax

```cpp
typedef enum D3D12_DEPTH_WRITE_MASK
{
    D3D12_DEPTH_WRITE_MASK_ZERO = 0,
    D3D12_DEPTH_WRITE_MASK_ALL = 1
} D3D12_DEPTH_WRITE_MASK
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DEPTH_WRITE_MASK_ZERO | Turn off writes to the depth-stencil buffer.  |
| D3D12_DEPTH_WRITE_MASK_ALL | Turn on writes to the depth-stencil buffer.  |

## Remarks

This enum is used by the [D3D12_DEPTH_STENCIL_DESC](../structs/d3d12_depth_stencil_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_DEPTH_STENCIL_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-depth-stencil-desc)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
