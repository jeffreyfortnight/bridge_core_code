---
author: sdgmiller
title: "XBTC_TEX_DIMENSION"
description: "Represents the dimensionality of a texture."
kindex: XBTC_TEX_DIMENSION
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_TEX_DIMENSION  
  
Represents the dimensionality of a texture.

## Syntax  
  
```cpp
enum XBTC_TEX_DIMENSION    
{  
    XBTC_TEX_DIMENSION_1D,  
    XBTC_TEX_DIMENSION_2D,  
    XBTC_TEX_DIMENSION_3D,  
    XBTC_TEX_DIMENSION_CUBE  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XBTC_TEX_DIMENSION_1D | 1D texture or buffer   |  
| XBTC_TEX_DIMENSION_2D | 2D texture or texture array   |  
| XBTC_TEX_DIMENSION_3D | 3D (volume) texture   |  
| XBTC_TEX_DIMENSION_CUBE | Cube map or cube-map array   |  
  
## Remarks  
  
`XBTC_TEX_DIMENSION` is used to set the dimensions of the texture.
  
The [XBTCCreateLinearTexture](../functions/xbtccreatelineartexture.md) function uses this enumeration.
  
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h    
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles    
  
## See also  
  
[XBTCCreateLinearTexture](../functions/xbtccreatelineartexture.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


