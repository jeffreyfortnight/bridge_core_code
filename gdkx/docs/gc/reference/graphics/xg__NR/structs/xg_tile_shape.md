---
author: sdgmiller
title: "XG_TILE_SHAPE (Xbox One family)"
description: "Stores a tile's width, height, and depth, in texels."
ms.assetid: T:Windows.Xbox.NativeReference.XG_TILE_SHAPE
kindex: XG_TILE_SHAPE structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TILE_SHAPE structure (Xbox One family)  
  
Stores a tile's width, height, and depth, in texels.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_TILE_SHAPE {
    UINT32 WidthInTexels;
    UINT32 HeightInTexels;
    UINT32 DepthInTexels;
} XG_TILE_SHAPE  
```
  
<a id="membersSection"></a>
  
### Members
  
*WidthInTexels*  
Type: UINT32  
  
The width of the tile, in texels.  
  
*HeightInTexels*  
Type: UINT32  
  
The height of the tile, in texels.  
  
*DepthInTexels*  
Type: UINT32  
  
The depth of the tile, in texels.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure stores the width, height, and depth of a tile, in texels, for the Xbox Graphics (XG) library. `XG_TILE_SHAPE` is used by the following XG library functions & methods:  
  
* [XGComputeTileShape](../functions/xgcomputetileshape.md)  
* [XGTextureAddressComputer::GetResourceTiling](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcetiling.md)  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

