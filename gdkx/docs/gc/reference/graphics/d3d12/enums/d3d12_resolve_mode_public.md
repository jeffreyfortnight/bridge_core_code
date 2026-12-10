---
author: sdgmiller
title: "D3D12_RESOLVE_MODE"
description: "Specifies a resolve operation."
kindex: D3D12_RESOLVE_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_resolve_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOLVE_MODE


Specifies a resolve operation.



## Syntax

```cpp
typedef enum D3D12_RESOLVE_MODE
{
    D3D12_RESOLVE_MODE_DECOMPRESS = 0,
    D3D12_RESOLVE_MODE_MIN = 1,
    D3D12_RESOLVE_MODE_MAX = 2,
    D3D12_RESOLVE_MODE_AVERAGE = 3
} D3D12_RESOLVE_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RESOLVE_MODE_DECOMPRESS | Resolves compressed source samples to their uncompressed values. When using this operation, the source and destination resources must have the same sample count, unlike the min, max, and average operations that require the destination to have a sample count of 1.  |
| D3D12_RESOLVE_MODE_MIN | Resolves the source samples to their minimum value. It can be used with any render target or depth stencil format.  |
| D3D12_RESOLVE_MODE_MAX | Resolves the source samples to their maximum value. It can be used with any render target or depth stencil format.  |
| D3D12_RESOLVE_MODE_AVERAGE | Resolves the source samples to their average value. It can be used with any non-integer render target format, including the depth plane. It can't be used with integer render target formats, including the stencil plane.  |

## Remarks

This enum is used by the [ID3D12GraphicsCommandList1::ResolveSubresourceRegion](../interfaces/id3d12graphicscommandlist1/methods/id3d12graphicscommandlist1_resolvesubresourceregion_public.md) function.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
