---
author: sdgmiller
title: "XBTCDecompressTextureAlloc"
description: "Creates and allocates a texture container for a tiled texture by decompressing a texture from an archive."
kindex: XBTCDecompressTextureAlloc
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCDecompressTextureAlloc  
  
Creates and allocates a texture container for a tiled texture by decompressing a texture from an archive.
  

## Syntax  
  
```cpp
HRESULT XBTCDecompressTextureAlloc(  
         XBTCTextureContainer** ppTextureContainer,  
         const XBTCArchive* pArchive,  
         uint32_t TextureIdx  
)  
```  
  
### Parameters  
  
*ppTextureContainer* &nbsp;&nbsp;\_Out\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)**  
  
A pointer to an address of an `XBTCTextureContainer`.
  
*pArchive* &nbsp;&nbsp;\_In\_  
Type: [XBTCArchive](../interfaces/XBTCArchive/xbtcarchive.md)*  
  
A pointer to an `XBTCArchive`.
  
*TextureIdx* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The zero-based index of the texture.
  
  
### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.
  
## Remarks  
  
This method extracts a texture from the archive and allocates a texture container.  
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


