---
author: sdgmiller
title: "D3D12_PACKED_MIP_INFO"
description: "Describes the tile structure of a tiled resource with mipmaps. (D3D12_PACKED_MIP_INFO)"
kindex: D3D12_PACKED_MIP_INFO
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_packed_mip_info.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PACKED_MIP_INFO


Describes the tile structure of a tiled resource with mipmaps.



## Syntax

```cpp
typedef struct D3D12_PACKED_MIP_INFO
{
    UINT8 NumStandardMips;
    UINT8 NumPackedMips;
    UINT NumTilesForPackedMips;
    UINT StartTileIndexInOverallResource;
} D3D12_PACKED_MIP_INFO
```

### Members
*NumStandardMips*  
Type: UINT8

The number of standard mipmaps in the tiled resource.


*NumPackedMips*  
Type: UINT8

The number of packed mipmaps in the tiled resource.


This number starts from the least detailed mipmap (either sharing tiles or using non standard tile layout).
This number is 0 if no such packing is in the resource.
For array surfaces, this value is the number of mipmaps that are packed for a given array slice where each array slice repeats the same packing.


On Tier_2 tiled resources hardware, mipmaps that fill at least one standard shaped tile in all dimensions are not allowed to be included in the set of packed mipmaps.
On Tier_1 hardware, mipmaps that are an integer multiple of one standard shaped tile in all dimensions are not allowed to be included in the set of packed mipmaps.
Mipmaps with at least one dimension less than the standard tile shape may or may not be packed.
When a given mipmap needs to be packed, all coarser mipmaps for a given array slice are considered packed as well.


*NumTilesForPackedMips*  
Type: UINT

The number of tiles for the packed mipmaps in the tiled resource.


If there is no packing, this value is meaningless and is set to 0.
Otherwise, it is set to the number of tiles that are needed to represent the set of packed mipmaps.
The pixel layout within the packed mipmaps is hardware specific.
If apps define only partial mappings for the set of tiles in packed mipmaps, read and write behavior is vendor specific and undefined.
For arrays, this value is only the count of packed mipmaps within the subresources for each array slice.


*StartTileIndexInOverallResource*  
Type: UINT

The offset of the first packed tile for the resource in the overall range of tiles.
If <b>NumPackedMips</b> is 0, this value is meaningless and is 0.
Otherwise, it is the offset of the first packed tile for the resource in the overall range of tiles for the resource.
A value of 0 for <b>StartTileIndexInOverallResource</b> means the entire resource is packed.
For array surfaces, this is the offset for the tiles that contain the packed mipmaps for the first array slice.
Packed mipmaps for each array slice in arrayed surfaces are at this offset past the beginning of the tiles for each array slice.


<div class="alert"><b>Note</b>  The number of overall tiles, packed or not, for a given array slice is simply the total number of tiles for the resource divided by the resource's array size,
so it is easy to locate the range of tiles for any given array slice, out of which <b>StartTileIndexInOverallResource</b> identifies which of those are packed.
</div>
<div> </div>


## Remarks

This structure is used by the [GetResourceTiling](../interfaces/id3d12device/methods/id3d12device_getresourcetiling_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_PACKED_MIP_INFO](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-packed-mip-info)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
