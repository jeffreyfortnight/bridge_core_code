---
author: sdgmiller
title: "GetResourceTiling"
description: "Gets info about how a tiled resource is broken into tiles. (ID3D12Device.GetResourceTiling)"
kindex: ID3D12Device::GetResourceTiling
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device-getresourcetiling.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device::GetResourceTiling


Gets info about how a tiled resource is broken into tiles.


## Syntax

```cpp
void GetResourceTiling(
    ID3D12Resource  pTiledResource,
    UINT  pNumTilesForEntireResource,
    D3D12_PACKED_MIP_INFO  pPackedMipDesc,
    D3D12_TILE_SHAPE  pStandardTileShapeForNonPackedMips,
    UINT  pNumSubresourceTilings,
    UINT FirstSubresourceTilingToGet,
    D3D12_SUBRESOURCE_TILING  pSubresourceTilingsForNonPackedMips
)
```

### Parameters
*pTiledResource [in]*  
Type: ID3D12Resource *

Specifies a tiled [ID3D12Resource](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Resource/id3d12resource_xs.md)  to get info about.


*pNumTilesForEntireResource [out, optional]*  
Type: UINT *

A pointer to a variable that receives the number of tiles needed to store the entire tiled resource.


*pPackedMipDesc [out, optional]*  
Type: D3D12_PACKED_MIP_INFO *

A pointer to a [D3D12_PACKED_MIP_INFO](../../../structs/d3d12_packed_mip_info_public.md) structure that <b>GetResourceTiling</b> fills with info about how the tiled resource's mipmaps are packed.


*pStandardTileShapeForNonPackedMips [out, optional]*  
Type: D3D12_TILE_SHAPE *

Specifies a [D3D12_TILE_SHAPE](../../../structs/d3d12_tile_shape_public.md) structure that <b>GetResourceTiling</b> fills with info about the tile shape. This is info about how pixels fit in the tiles, independent of tiled resource's dimensions, not including packed mipmaps. If the entire tiled resource is packed, this parameter is meaningless because the tiled resource has no defined layout for packed mipmaps. In this situation, <b>GetResourceTiling</b> sets the members of D3D12_TILE_SHAPE to zeros.


*pNumSubresourceTilings [in, out, optional]*  
Type: UINT *

A pointer to a variable that contains the number of tiles in the subresource. On input, this is the number of subresources to query tilings for; on output, this is the number that was actually retrieved at <i>pSubresourceTilingsForNonPackedMips</i> (clamped to what's available).


*FirstSubresourceTilingToGet [in]*  
Type: UINT

The number of the first subresource tile to get. <b>GetResourceTiling</b> ignores this parameter if the number that <i>pNumSubresourceTilings</i> points to is 0.


*pSubresourceTilingsForNonPackedMips [out]*  
Type: D3D12_SUBRESOURCE_TILING *

Specifies a [D3D12_SUBRESOURCE_TILING](../../../structs/d3d12_subresource_tiling_public.md) structure that <b>GetResourceTiling</b> fills with info about subresource tiles. If subresource tiles are part of packed mipmaps, <b>GetResourceTiling</b> sets the members of D3D12_SUBRESOURCE_TILING to zeros, except the <i>StartTileIndexInOverallResource</i> member, which <b>GetResourceTiling</b> sets to D3D12_PACKED_TILE (0xffffffff). The D3D12_PACKED_TILE constant indicates that the whole <b>D3D12_SUBRESOURCE_TILING</b> structure is meaningless for this situation, and the info that the <i>pPackedMipDesc</i> parameter points to applies.


### Return value
Type: void

None.

## Remarks

To estimate the total resource size of textures needed when calculating heap sizes and calling [CreatePlacedResource](./id3d12device_createplacedresource_public.md), use [GetResourceAllocationInfo](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) instead of <b>GetResourceTiling</b>.
<b>GetResourceTiling</b> cannot be used for this.


For more information on tiled resources, refer to [Volume Tiled Resources](https://learn.microsoft.com/windows/desktop/direct3d12/volume-tiled-resources).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12Device](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)



[Subresources](https://learn.microsoft.com/windows/desktop/direct3d12/subresources)


