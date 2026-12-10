---
author: sdgmiller
title: "XG_TILE_MODE (Xbox One family)"
description: "Represents the tile mode used by a 1D, 2D, or 3D texture. Special usages of texturesâ€”such as depth, stencil, and presentable buffersâ€”require the use of specific tile mode indices."
ms.assetid: T:Windows.Xbox.NativeReference.XG_TILE_MODE
kindex: XG_TILE_MODE
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_TILE_MODE (Xbox One family)  
  
Represents the tile mode used by a 1D, 2D, or 3D texture. Special usages of texturesâ€”such as depth, stencil, and presentable buffersâ€”require the use of specific tile mode indices.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_TILE_MODE
{
    XG_TILE_MODE_INVALID = -1,
    XG_TILE_MODE_COMP_DEPTH_0 = 0,
    XG_TILE_MODE_COMP_DEPTH_1 = 1,
    XG_TILE_MODE_COMP_DEPTH_2 = 2,
    XG_TILE_MODE_COMP_DEPTH_3 = 3,
    XG_TILE_MODE_COMP_DEPTH_4 = 4,
    XG_TILE_MODE_UNC_DEPTH_5 = 5,
    XG_TILE_MODE_UNC_DEPTH_6 = 6,
    XG_TILE_MODE_UNC_DEPTH_7 = 7,
    XG_TILE_MODE_LINEAR = 8,
    XG_TILE_MODE_DISPLAY = 9,
    XG_TILE_MODE_2D_DISPLAY = 10,
    XG_TILE_MODE_TILED_DISPLAY = 11,  
    XG_TILE_MODE_TILED_2D_DISPLAY = 12,  
    XG_TILE_MODE_1D_THIN = 13,
    XG_TILE_MODE_2D_THIN = 14,
    XG_TILE_MODE_3D_THIN = 15,  
    XG_TILE_MODE_TILED_1D_THIN = 16,
    XG_TILE_MODE_TILED_2D_THIN = 17,
    XG_TILE_MODE_TILED_3D_THIN = 18,  
    XG_TILE_MODE_1D_THICK = 19,  
    XG_TILE_MODE_2D_THICK = 20,  
    XG_TILE_MODE_3D_THICK = 21,  
    XG_TILE_MODE_TILED_1D_THICK = 22,  
    XG_TILE_MODE_TILED_2D_THICK = 23,  
    XG_TILE_MODE_TILED_3D_THICK = 24,  
    XG_TILE_MODE_2D_XTHICK = 25,  
    XG_TILE_MODE_3D_XTHICK = 26,  
    XG_TILE_MODE_RESERVED_27 = 27,
    XG_TILE_MODE_RESERVED_28 = 28,
    XG_TILE_MODE_RESERVED_29 = 29,
    XG_TILE_MODE_RESERVED_30 = 30,
    XG_TILE_MODE_LINEAR_GENERAL = 31,
    XG_TILE_MODE_TILED_2D_DEPTH = XG_TILE_MODE_UNC_DEPTH_7,  
}  
```
  
<a id="ID4EYE"></a>
  
## Constants  
  
| Constant| Description| 
| --- | --- | 
| XG_TILE_MODE_INVALID| Invalid. | 
| XG_TILE_MODE_COMP_DEPTH_0| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_COMP_DEPTH_1| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_COMP_DEPTH_2| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_COMP_DEPTH_3| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_COMP_DEPTH_4| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_UNC_DEPTH_5| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_UNC_DEPTH_6| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_UNC_DEPTH_7| Tile mode for depth buffers for textures. | 
| XG_TILE_MODE_LINEAR| Used for linear textures (no swizzling), such as dynamic and staging usage textures. Has pitch requirements. | 
| XG_TILE_MODE_DISPLAY| Used for display (swap chain) textures. | 
| XG_TILE_MODE_2D_DISPLAY| Used for display (swap chain) textures. Has higher performance than that of XG_TILE_MODE_DISPLAY. | 
| XG_TILE_MODE_TILED_DISPLAY | Not used by the driver.   |  
| XG_TILE_MODE_TILED_2D_DISPLAY | Not used by the driver.  |  
| XG_TILE_MODE_1D_THIN| Used for non-tiled resources and non-*rendertarget* textures. | 
| XG_TILE_MODE_2D_THIN| Used for non-tiled resources and *rendertarget* textures. | 
| XG_TILE_MODE_3D_THIN | Not used by the driver.  |  
| XG_TILE_MODE_TILED_1D_THIN| Used for tiled resources and non-*rendertarget* textures. | 
| XG_TILE_MODE_TILED_2D_THIN| Used for tiled resources and *rendertarget* textures. | 
| XG_TILE_MODE_TILED_3D_THIN | Not used by the driver.   |  
| XG_TILE_MODE_1D_THICK | Not used by the driver.  |  
| XG_TILE_MODE_2D_THICK | Not used by the driver.   |  
| XG_TILE_MODE_3D_THICK | Not used by the driver.   |  
| XG_TILE_MODE_TILED_1D_THICK | Not used by the driver.  |  
| XG_TILE_MODE_TILED_2D_THICK | Not used by the driver.  |  
| XG_TILE_MODE_TILED_3D_THICK | Not used by the driver.  |  
| XG_TILE_MODE_2D_XTHICK | Not used by the driver.  |  
| XG_TILE_MODE_3D_XTHICK | Not used by the driver. |  
| XG_TILE_MODE_RESERVED_27| Reserved | 
| XG_TILE_MODE_RESERVED_28| Reserved | 
| XG_TILE_MODE_RESERVED_29| Reserved | 
| XG_TILE_MODE_RESERVED_30| Reserved | 
| XG_TILE_MODE_LINEAR_GENERAL| Strictly linear. Used for buffers. | 
| XG_TILE_MODE_TILED_2D_DEPTH| Tiled 2D depth. | 
  
<a id="remarks"></a>
  
## Remarks  
  
The GPU is capable of swizzling texels within a texture, in 32 different patterns represented by the **XG_TILE_MODE** enumeration.  The driver uses only a subset of the 32 patterns at a time.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

