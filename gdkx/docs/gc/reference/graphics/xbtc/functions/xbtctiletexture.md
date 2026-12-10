---
author: sdgmiller
title: "XBTCTileTexture"
description: "Creates and allocates a texture container for a tiled texture by swizzling the memory of a linear texture container."
kindex: XBTCTileTexture
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTileTexture
  
Creates and allocates a texture container for a tiled texture by swizzling the memory of a linear texture container.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
HRESULT XBTCTileTexture(  
         XBTCTextureContainer** ppTiledTexture,  
         const XBTCTextureContainer* pLinearTexture,  
         XBTC_TILING_MODE TilingMode  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters  
  
*ppTiledTexture* &nbsp;&nbsp;\_Out\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)\*\*  
  
The tiled texture to be created.  
  
*pLinearTexture* &nbsp;&nbsp;\_In\_  
Type: XBTCTextureContainer\*  
  
The linear texture to be swizzled.  
  
*TilingMode* &nbsp;&nbsp;\_In\_  
Type: [XBTC_TILING_MODE](../enums/xbtc_tiling_mode.md)  
  
The tiling mode to be applied to *pLinearTexture*.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: HRESULT  
  
Returns `S_OK` if successful; otherwise, returns an HRESULT error code.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method creates a tiled texture from a linear texture. The method swizzles the memory for a linear texture in an `XBTCTextureContainer` specified in `pLinearTexture`, using the tiling mode in `TilingMode`, and then returns the resulting tiled texture in the `XBTCTextureContainer` specified in `ppTiledTexture`. You can also use the [XBTCDetileTexture](./xbtcdetiletexture.md) method to unswizzle the memory of an `XBTCTextureContainer` for a tiled texture to create a linear texture in an `XBTCTextureContainer`. For more information about XBTC functionality, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTCompressTexture](./xbtccompresstexture.md)  
[XBTCTileAndCompressTexture](./xbtctileandcompresstexture.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


