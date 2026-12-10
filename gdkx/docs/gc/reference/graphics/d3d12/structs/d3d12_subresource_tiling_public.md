---
author: sdgmiller
title: "D3D12_SUBRESOURCE_TILING"
description: "Describes a tiled subresource volume. (D3D12_SUBRESOURCE_TILING)"
kindex: D3D12_SUBRESOURCE_TILING
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subresource_tiling.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBRESOURCE_TILING


Describes a tiled subresource volume.



## Syntax

```cpp
typedef struct D3D12_SUBRESOURCE_TILING
{
    UINT WidthInTiles;
    UINT16 HeightInTiles;
    UINT16 DepthInTiles;
    UINT StartTileIndexInOverallResource;
} D3D12_SUBRESOURCE_TILING
```

### Members
*WidthInTiles*  
Type: UINT

The width in tiles of the subresource.


*HeightInTiles*  
Type: UINT16

The height in tiles of the subresource.


*DepthInTiles*  
Type: UINT16

The depth in tiles of the subresource.


*StartTileIndexInOverallResource*  
Type: UINT

The index of the tile in the overall tiled subresource to start with.


## Remarks

This structure is used by the [GetResourceTiling](../interfaces/id3d12device/methods/id3d12device_getresourcetiling_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_SUBRESOURCE_TILING](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-subresource-tiling)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
