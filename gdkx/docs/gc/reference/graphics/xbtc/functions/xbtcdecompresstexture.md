---
author: sdgmiller
title: "XBTCDecompressTexture"
description: "Decompresses an archived texture into tiled memory."
kindex: XBTCDecompressTexture
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCDecompressTexture  
  
Decompresses an archived texture into tiled memory.
  

## Syntax  
  
```cpp
HRESULT XBTCDecompressTexture(  
         void* pTiledMemory,  
         size_t UncompressedSize,  
         const XBTCArchive* pArchive,  
         uint32_t TextureIdx  
)  
```  
  
### Parameters  
  
*pTiledMemory* &nbsp;&nbsp;\_Out\_writes\_(UncompressedSize)  
Type: void\*  
  
Pointer to the tiled memory.
  
*UncompressedSize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Size, in bytes, of the uncompressed texture.
  
*pArchive* &nbsp;&nbsp;\_In\_  
Type: [XBTCArchive](../interfaces/XBTCArchive/xbtcarchive.md)\*  
  
A pointer to an `XBTCArchive` instance.
  
*TextureIdx* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The zero-based index of the texture.
  
  
  
### Return value
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.
  
## Remarks  
  
`XBTCDecompressTexture` decompreses an archived texture and writes to pre-allocated tiled texture memory.
For more information about allocating a tiled texture and then decompressing into it, see [XBTCDecompressTextureAlloc](../features\graphics\newfeatures\xbtc/xbtc.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


