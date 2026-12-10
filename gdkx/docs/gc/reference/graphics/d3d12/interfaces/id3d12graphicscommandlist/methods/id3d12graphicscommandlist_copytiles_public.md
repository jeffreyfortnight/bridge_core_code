---
author: sdgmiller
title: "CopyTiles"
description: "Copies tiles from buffer to tiled resource or vice versa. (ID3D12GraphicsCommandList.CopyTiles)"
kindex: ID3D12GraphicsCommandList::CopyTiles
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist-copytiles.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList::CopyTiles


Copies tiles from buffer to tiled resource or vice versa.


## Syntax

```cpp
void CopyTiles(
    ID3D12Resource  pTiledResource,
    const D3D12_TILED_RESOURCE_COORDINATE  pTileRegionStartCoordinate,
    const D3D12_TILE_REGION_SIZE  pTileRegionSize,
    ID3D12Resource  pBuffer,
    UINT64 BufferStartOffsetInBytes,
    D3D12_TILE_COPY_FLAGS Flags
)
```

### Parameters
*pTiledResource [in]*  
Type: ID3D12Resource *

A pointer to a tiled resource.


*pTileRegionStartCoordinate [in]*  
Type: const D3D12_TILED_RESOURCE_COORDINATE *

A pointer to a
[D3D12_TILED_RESOURCE_COORDINATE](../../../structs/d3d12_tiled_resource_coordinate_public.md) structure that describes the starting coordinates of the tiled resource.


*pTileRegionSize [in]*  
Type: const D3D12_TILE_REGION_SIZE *

A pointer to a [D3D12_TILE_REGION_SIZE](../../../structs/d3d12_tile_region_size_public.md) structure that describes the size of the tiled region.


*pBuffer [in]*  
Type: ID3D12Resource *

A pointer to an [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md) that represents a default, dynamic, or staging buffer.


*BufferStartOffsetInBytes*  
Type: UINT64

The offset in bytes into the buffer at <i>pBuffer</i> to start the operation.


*Flags*  
Type: D3D12_TILE_COPY_FLAGS

A combination of [D3D12_TILE_COPY_FLAGS](../../../enums/d3d12_tile_copy_flags_public.md)-typed values that are combined by using a bitwise OR operation and that identifies how to copy tiles.


### Return value
Type: void

None.

## Remarks

<b>CopyTiles</b> drops write operations to
unmapped areas and handles read operations from unmapped areas
(except on Tier_1 tiled resources,
where reading and writing unmapped areas is invalid - refer to [D3D12_TILED_RESOURCES_TIER](../../../enums/d3d12_tiled_resources_tier_public.md)).


If a copy operation involves writing to the same memory location multiple times because multiple locations in the
destination resource are mapped to the same tile memory, the resulting write operations to multi-mapped tiles are
non-deterministic and non-repeatable; that is, accesses to the tile memory happen in whatever order the hardware
happens to execute the copy operation.

The tiles involved in the copy operation can't include tiles that contain packed mipmaps or results of the copy
operation are undefined. To transfer data to and from mipmaps that the hardware packs into the one-or-more tiles that constitute the packed mips, you must
use the standard (that is, non-tile specific) copy APIs
like [CopyTextureRegion](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md).

<b>CopyTiles</b> does copy data in a slightly different pattern than the standard copy methods.

The memory layout of the tiles in the non-tiled buffer resource side of the copy operation is linear in memory within 64 KB tiles, which the hardware and driver swizzle and de-swizzle per tile as appropriate when they transfer to and from a tiled resource. For multisample antialiasing (MSAA) surfaces, the hardware and driver traverse each pixel's samples in sample-index order before they move to the next pixel. For tiles that are partially filled on the right side (for a surface that has a width not a multiple of tile width in pixels), the pitch and stride to move down a row is the full size in bytes of the number pixels that would fit across the tile if the tile was full. So, there can be a gap between each row of pixels in memory. Mipmaps that are smaller than a tile are not packed together in the linear layout, which might seem to be a waste of memory space, but as mentioned you can't use <b>CopyTiles</b> to copy to mipmaps that the hardware packs together. You can just use generic copy APIs, like [CopyTextureRegion](../gc\reference\graphics\d3d12_x\interfaces\id3d12graphicscommandlist/id3d12graphicscommandlist.md), to copy small mipmaps individually.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12GraphicsCommandList](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12GraphicsCommandList/id3d12graphicscommandlist_xs.md)



[Tiled resources](https://learn.microsoft.com/windows/desktop/direct3d11/tiled-resources)


