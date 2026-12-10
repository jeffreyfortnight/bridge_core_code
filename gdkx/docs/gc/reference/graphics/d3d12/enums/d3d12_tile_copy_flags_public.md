---
author: sdgmiller
title: "D3D12_TILE_COPY_FLAGS"
description: "Specifies how to copy a tile."
kindex: D3D12_TILE_COPY_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_tile_copy_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILE_COPY_FLAGS


Specifies how to copy a tile.



## Syntax

```cpp
typedef enum D3D12_TILE_COPY_FLAGS
{
    D3D12_TILE_COPY_FLAG_NONE = 0,
    D3D12_TILE_COPY_FLAG_NO_HAZARD = 1,
    D3D12_TILE_COPY_FLAG_LINEAR_BUFFER_TO_SWIZZLED_TILED_RESOURCE = 2,
    D3D12_TILE_COPY_FLAG_SWIZZLED_TILED_RESOURCE_TO_LINEAR_BUFFER = 4
} D3D12_TILE_COPY_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_TILE_COPY_FLAG_NONE | No tile-copy flags are specified.  |
| D3D12_TILE_COPY_FLAG_NO_HAZARD | Indicates that the GPU isn't currently referencing any of the portions of destination memory being written.  |
| D3D12_TILE_COPY_FLAG_LINEAR_BUFFER_TO_SWIZZLED_TILED_RESOURCE | Indicates that the [ID3D12GraphicsCommandList::CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md) operation involves copying a linear buffer to a swizzled tiled resource. This means to copy tile data from the specified buffer location, reading tiles sequentially, to the specified tile region (in x,y,z order if the region is a box), swizzling to optimal hardware memory layout as needed. In this <b>ID3D12GraphicsCommandList::CopyTiles</b> call, you specify the source data with the  <i>pBuffer</i> parameter and the destination with the <i>pTiledResource</i> parameter.  |
| D3D12_TILE_COPY_FLAG_SWIZZLED_TILED_RESOURCE_TO_LINEAR_BUFFER | Indicates that the [ID3D12GraphicsCommandList::CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md) operation involves copying a swizzled tiled resource to a linear buffer. This means to copy tile data from the tile region, reading tiles sequentially (in x,y,z order if the region is a box), to the specified buffer location, deswizzling to linear memory layout as needed. In this <b>ID3D12GraphicsCommandList::CopyTiles</b> call, you specify the source data with the <i>pTiledResource</i> parameter and the destination with the  <i>pBuffer</i> parameter.  |

## Remarks

This enum is used by the [CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
