---
author: sdgmiller
title: "D3D12_TILED_RESOURCE_COORDINATE"
description: "Describes the coordinates of a tiled resource. (D3D12_TILED_RESOURCE_COORDINATE)"
kindex: D3D12_TILED_RESOURCE_COORDINATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tiled_resource_coordinate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILED_RESOURCE_COORDINATE


Describes the coordinates of a tiled resource.



## Syntax

```cpp
typedef struct D3D12_TILED_RESOURCE_COORDINATE
{
    UINT X;
    UINT Y;
    UINT Z;
    UINT Subresource;
} D3D12_TILED_RESOURCE_COORDINATE
```

### Members
*X*  
Type: UINT

The x-coordinate of the tiled resource.


*Y*  
Type: UINT

The y-coordinate of the tiled resource.


*Z*  
Type: UINT

The z-coordinate of the tiled resource.


*Subresource*  
Type: UINT

The index of the subresource for the tiled resource.

For mipmaps that use nonstandard tiling, or are packed, or both use nonstandard tiling and are packed, any subresource value that indicates any of the packed mipmaps all refer to the same tile. Additionally, the X coordinate is used to indicate a tile within the packed mip region, rather than a logical region of a single subresource. The Y and Z coordinates must be zero.


## Remarks

This structure is used by the [CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md), [CopyTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copytilemappings_public.md) and [UpdateTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md) methods.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_TILED_RESOURCE_COORDINATE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-tiled-resource-coordinate)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
