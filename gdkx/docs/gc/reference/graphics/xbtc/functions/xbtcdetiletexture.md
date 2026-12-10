---
author: sdgmiller
title: "XBTCDetileTexture"
description: "Creates a linear texture container and detiles the source texture into the new container."
kindex: XBTCDetileTexture
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCDetileTexture  
  
Creates a linear texture container and detiles the source texture into the new container.
  

## Syntax  
  
```cpp
HRESULT XBTCDetileTexture(  
         XBTCTextureContainer** ppLinearTexture,  
         const XBTCTextureContainer* pTiledTexture  
)  
```  
  
### Parameters  
  
*ppLinearTexture* &nbsp;&nbsp;\_Out\_  
Type: XBTCTextureContainer\*\*  
  
Pointer to an address of an `XBTCTexturecontainer`.
  
*pTiledTexture* &nbsp;&nbsp;\_In\_  
Type: XBTCTextureContainer\*  
  
Pointer to an `XBTCTextureContainer`.
  
### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.

## Remarks  
  
`XBTCDetileTexture` creates a linear texture container and detiles the source texture into the new container.
For more information about decompressing and detiling a texture, see [XBTCDecompressAndDetileTextureAlloc](../features\graphics\newfeatures\xbtc/xbtc.md).
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


