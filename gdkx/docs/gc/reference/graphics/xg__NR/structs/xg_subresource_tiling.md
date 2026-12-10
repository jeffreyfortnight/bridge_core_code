---
author: sdgmiller
title: "XG_SUBRESOURCE_TILING (Xbox One family)"
description: "Controls tiling of subresources."
ms.assetid: T:Windows.Xbox.NativeReference.XG_SUBRESOURCE_TILING
kindex: XG_SUBRESOURCE_TILING structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_SUBRESOURCE_TILING structure (Xbox One family)  
  
Controls tiling of subresources.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_SUBRESOURCE_TILING {
    UINT32 WidthInTiles;
    UINT16 HeightInTiles;
    UINT16 DepthInTiles;
    UINT32 StartTileIndexInOverallResource;
} XG_SUBRESOURCE_TILING  
```
  
<a id="membersSection"></a>
  
### Members
  
*WidthInTiles*  
Type: UINT32  
  
The subresource's width, in tiles.  
  
*HeightInTiles*  
Type: UINT16  
  
The subresource's height, in tiles.  
  
*DepthInTiles*  
Type: UINT16  
  
The subresource's depth, in tiles.  
  
*StartTileIndexInOverallResource*  
Type: UINT32  
  
The index of the starting tile in the overall resource that contains the subresource.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure controls tiling of subresources in the Xbox Graphics (XG) library. `XG_SUBRESOURCE_TILING` is used by the [XGTextureAddressComputer::GetResourceTiling](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcetiling.md) method in the XG library.  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

