---
author: sdgmiller
title: "D3D12_TILE_REGION_SIZE"
description: "Describes the size of a tiled region. (D3D12_TILE_REGION_SIZE)"
kindex: D3D12_TILE_REGION_SIZE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tile_region_size.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILE_REGION_SIZE


Describes the size of a tiled region.



## Syntax

```cpp
typedef struct D3D12_TILE_REGION_SIZE
{
    UINT NumTiles;
    BOOL UseBox;
    UINT Width;
    UINT16 Height;
    UINT16 Depth;
} D3D12_TILE_REGION_SIZE
```

### Members
*NumTiles*  
Type: UINT

The number of tiles in the tiled region.


*UseBox*  
Type: BOOL

Specifies whether the runtime uses the <b>Width</b>, <b>Height</b>, and <b>Depth</b> members to define the region.


If <b>TRUE</b>, the runtime uses the <b>Width</b>, <b>Height</b>, and <b>Depth</b> members to define the region. In this case,  <b>NumTiles</b> should be equal to <b>Width</b> *  <b>Height</b> * <b>Depth</b>.

If <b>FALSE</b>, the runtime ignores the <b>Width</b>, <b>Height</b>, and <b>Depth</b> members and uses the <b>NumTiles</b> member to traverse tiles in the resource linearly across x, then y, then z (as applicable) and then spills over mipmaps/arrays in subresource order.  For example, use this technique to map an entire resource at once.


Regardless of whether you specify <b>TRUE</b> or <b>FALSE</b> for <b>UseBox</b>, you use a [D3D12_TILED_RESOURCE_COORDINATE](./d3d12_tiled_resource_coordinate_public.md) structure to specify the starting location for the region within the resource as a separate parameter outside of this structure by using x, y, and z coordinates.


When the region includes mipmaps that are packed with nonstandard tiling, <b>UseBox</b> must be <b>FALSE</b> because tile dimensions are not standard and the app only knows a count of how many tiles are consumed by the packed area, which is per array slice.  The corresponding (separate) starting location parameter uses x to offset into the flat range of tiles in this case, and y and z coordinates must each be 0.


*Width*  
Type: UINT

The width of the tiled region, in tiles. Used for buffer and 1D, 2D, and 3D textures.


*Height*  
Type: UINT16

The height of the tiled region, in tiles. Used for 2D and 3D textures.


*Depth*  
Type: UINT16

The depth of the tiled region, in tiles. Used for 3D textures or arrays. For arrays, used for advancing in depth jumps to next slice of same mipmap size, which isn't contiguous in the subresource counting space if there are multiple mipmaps.


## Remarks

This structure is used by the [CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md), [CopyTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copytilemappings_public.md) and [UpdateTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md) methods.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_TILE_REGION_SIZE](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-tile-region-size)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

