---
author: sdgmiller
title: "XG_PACKED_MIP_DESC (Xbox One family)"
description: "Describes the tile structure of a tiled resource with mipmaps."
ms.assetid: T:Windows.Xbox.NativeReference.XG_PACKED_MIP_DESC
kindex: XG_PACKED_MIP_DESC structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_PACKED_MIP_DESC structure (Xbox One family)  
  
Describes the tile structure of a tiled resource with mipmaps.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_PACKED_MIP_DESC {
    UINT8 NumStandardMips;
    UINT8 NumPackedMips;
    UINT32 NumTilesForPackedMips;
    UINT32 StartTileIndexInOverallResource;
} XG_PACKED_MIP_DESC  
```
  
<a id="membersSection"></a>
  
### Members
  
*NumStandardMips*  
Type: UINT8  
  
The number of standard mipmaps in the tiled resource.  
  
*NumPackedMips*  
Type: UINT8  
  
The number of packed mipmaps in the tiled resource.  
  
*NumTilesForPackedMips*  
Type: UINT32  
  
The number of tiles for the packed mipmaps in the tiled resource.  
  
*StartTileIndexInOverallResource*  
Type: UINT32  
  
The starting offset of the first packed tile for the resource in the overall range of tiles.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by the API item [XGTextureAddressComputer::GetResourceTiling](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcetiling.md) to describe the tile structure of a tiled resource created by using the `XG_RESOURCE_MISC_TILED` constant from the [XG_RESOURCE_MISC_FLAG](../enums/xg_resource_misc_flag.md) enumeration.  
  
The value of `NumStandardMips` starts from the least detailed mipmap (either sharing tiles or using non standard tile layout). This number is 0 if no such packing is in the resource. For array surfaces, `NumStandardMips` is the number of mipmaps that are packed for a given array slice where each array slice repeats the same packing.  
  
If the entire resource is not packed, the value of both `NumPackedMips` and `StartTileIndexInOverallResource` is set to 0. If the entire resource is packed, only the value of `StartTileIndexInOverallResource` is set to 0.  
  
Otherwise, `NumPackedMips` is set to the number of tiles that are needed to represent the set of packed mipmaps and `StartTileIndexInOverallResource` is set to the offset of the first packed tile for the resource in the overall range of tiles for the resource. For arrays, `NumPackedMips` is set to only the count of packed mipmaps within the subresources for each array slice and `StartTileIndexInOverallResource` is set to the offset for the tiles that contain the packed mipmaps for the first array slice. Packed mipmaps for each array slice in arrayed surfaces are at this offset past the beginning of the tiles for each array slice.  
  
> **Note:**    
> The number of overall tiles, packed or not, for a given array slice is simply the total number of tiles for the resource divided by the resource's array size, so it is easy to locate the range of tiles for any given array slice, out of which `StartTileIndexInOverallResource` identifies which of those are packed.  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

