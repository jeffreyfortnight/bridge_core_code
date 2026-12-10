---
author: sdgmiller
title: "XBTC_TILING_MODE"
description: "Represents the tiling mode of a tiled texture."
kindex: XBTC_TILING_MODE
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_TILING_MODE  
  
Represents the tiling mode of a tiled texture.  

## Syntax  
  
```cpp
enum XBTC_TILING_MODE    
{  
    XBTC_TILING_SCARLETT_LINEAR,  
    XBTC_TILING_SCARLETT_256B,  
    XBTC_TILING_SCARLETT_4KB,  
    XBTC_TILING_SCARLETT_64KB,  
    XBTC_TILING_STANDARD_SWIZZLE  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XBTC_TILING_SCARLETT_LINEAR | Texel elements are arranged in row major (linear) order, mips are 256B aligned. |  
| XBTC_TILING_SCARLETT_256B | Tiles are 256B (e.g.  4x4  16B blocks,   8x4  8B blocks).   |  
| XBTC_TILING_SCARLETT_4KB | Tiles are 4KB  (e.g. 16x16 16B blocks,  32x16 8B blocks).  |  
| XBTC_TILING_SCARLETT_64KB | Tiles are 64KB (e.g. 64x64 16B blocks, 128x64 8B blocks).   |  
| XBTC_TILING_STANDARD_SWIZZLE | Tiles are 64KB but use D3D Standard Swizzle   |  
  
  
## Remarks  
  
`XBTC_TILING_MODE` is used to set the swizzle pattern for efficient texturing. The tile size designates the amount of memory that is swizzled before proceeding linearly. Tiles are row major order, i.e. "typewriter" order, and each row must end on a whole tile.

The tiling mode also determines how many mip levels fit inside of the "mip tail". The mip tail is a single texture tile that packs several mip levels into it using a binary subdivision scheme. Because the tile is indivisible, this may serve as a "base texture" on which to stream more mip levels.

Scarlett (native) tiling modes refer to *_D modes or XG_SWIZZLE_MODE_*_D except in the case of 3D textures where they must use *_S.

D3D Standard Swizzle refers to XG_SWIZZLE_MODE_64KB_S.

The following functions use this enumeration:

* [XBTCTileTexture](../functions/xbtctiletexture.md)
* [XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md)
  
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
For more information about XBTC members, see [XBTC](../features\graphics\newfeatures\xbtc/xbtc.md).
  
## Requirements  
  
**Header:** XBTC.h    
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles    
  
## See also  
  
[XBTCTileTexture](../functions/xbtctiletexture.md)
[XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


