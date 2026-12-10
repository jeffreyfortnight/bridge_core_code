---
author: sdgmiller
title: "D3D12_TILE_SHAPE"
description: "Describes the shape of a tile by specifying its dimensions. (D3D12_TILE_SHAPE)"
kindex: D3D12_TILE_SHAPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tile_shape.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILE_SHAPE


Describes the shape of a tile by specifying its dimensions.



## Syntax

```cpp
typedef struct D3D12_TILE_SHAPE
{
    UINT WidthInTexels;
    UINT HeightInTexels;
    UINT DepthInTexels;
} D3D12_TILE_SHAPE
```

### Members
*WidthInTexels*  
Type: UINT

The width in texels of the tile.


*HeightInTexels*  
Type: UINT

The height in texels of the tile.


*DepthInTexels*  
Type: UINT

The depth in texels of the tile.


## Remarks

This structure is used by the [GetResourceTiling](../interfaces/id3d12device/methods/id3d12device_getresourcetiling_public.md)     method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_TILE_SHAPE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-tile-shape)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
