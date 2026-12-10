---
author: sdgmiller
title: "XG_TILE_SHAPE_ELEMENTS (Xbox One family)"
description: "Stores the width, height, and depth of a tile, in elements."
ms.assetid: T:Windows.Xbox.NativeReference.XG_TILE_SHAPE_ELEMENTS
kindex: XG_TILE_SHAPE_ELEMENTS structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TILE_SHAPE_ELEMENTS structure (Xbox One family)  
  
Stores a tile's width, height, and depth, in elements.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_TILE_SHAPE_ELEMENTS {
    UINT32 WidthInElements;
    UINT32 HeightInElements;
    UINT32 DepthInElements;
} XG_TILE_SHAPE_ELEMENTS  
```
  
<a id="membersSection"></a>
  
### Members  
  
*WidthInElements*  
Type: UINT32  
  
The width of the tile, in elements.  
  
*HeightInElements*  
Type: UINT32  
  
The height of the tile, in elements.  
  
*DepthInElements*  
Type: UINT32  
  
The depth of the tile, in elements.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure stores the width, height, and depth of a tile, in elements, for the Xbox Graphics (XG) library. `XG_TILE_SHAPE_ELEMENTS` is used by the [XGComputeTileShape](../functions/xgcomputetileshape.md) function in the XG library.  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

