---
author: sdgmiller
title: "XBTCDecompressAndDetileTextureAlloc"
description: "Creates and allocates a texture container for a linear texture by decompressing and detiling a texture from an archive."
kindex: XBTCDecompressAndDetileTextureAlloc
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCDecompressAndDetileTextureAlloc  
  
Creates and allocates a texture container for a linear texture by decompressing and detiling a texture from an archive.
  

## Syntax  
  
```cpp
HRESULT XBTCDecompressAndDetileTextureAlloc(  
         XBTCTextureContainer** ppTextureContainer,  
         const XBTCArchive* pArchive,  
         uint32_t TextureIdx  
)  
```  
  
### Parameters  
  
*ppTextureContainer* &nbsp;&nbsp;\_Out\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)\*\*  
  
A pointer to an address of an `XBTCTextureContainer`.
  
*pArchive* &nbsp;&nbsp;\_In\_  
Type: [XBTCArchive](../interfaces/XBTCArchive/xbtcarchive.md)\*  
  
A pointer to an `XBTCArchive`.
  
*TextureIdx* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The zero-based index of the texture.
  

  
### Return value
Type: HRESULT
  
HRESULT success or error code.
  
## Remarks  
  
`XBTCDecompressAndDetileTextureAlloc` creates and allocates a texture container for a linear texture by decompressing and detiling a texture from an archive.
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


