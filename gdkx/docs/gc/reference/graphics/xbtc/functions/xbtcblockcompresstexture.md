---
author: sdgmiller
title: "XBTCBlockCompressTexture"
description: "Creates, allocates a texture container for, and block-compresses a linear texture."
kindex: XBTCBlockCompressTexture
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCBlockCompressTexture  
  
Creates, allocates a texture container for, and block-compresses a linear texture.

## Syntax  
  
```cpp
HRESULT XBTCBlockCompressTexture(  
         XBTCTextureContainer** ppBCTexture,  
         const XBTCTextureContainer* pSourceTexture,  
         DXGI_FORMAT BlockCompressFormat,  
         XBTC_ENCODING_OPTIONS Options= XBTC_DEFAULT_ENCODING_OPTIONS,  
         XBTC_ENCODING_STATS* pStats= nullptr  
)  
```  
  
### Parameters  
  
*ppBCTexture* &nbsp;&nbsp;\_Out\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)\*\*  
  
A pointer to an address of an `XBTCTextureContainer`.
  
*pSourceTexture* &nbsp;&nbsp;\_In\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)\*  
  
A pointer to the source `XBTCTextureContainer`.
  
*BlockCompressFormat* &nbsp;&nbsp;\_In\_  
Type: DXGI_FORMAT  
  
Texture format (for BCPack).  
  
*Options* &nbsp;&nbsp;\_In\_  
Type: [XBTC_ENCODING_OPTIONS](../structs/xbtc_encoding_options.md)  
  
Compression encoding options.    
  
*pStats* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XBTC_ENCODING_STATS*](../structs/xbtc_encoding_stats.md)  
  
On return contains encoding statistics for the compression operation.    
  
  
### Return value
  
Type: HRESULT
  
HRESULT success or error code.
  
## Remarks  
  
`XBTCBlockCompressTexture` block-compresses (encodes to a BCn format) a linear source texture. 
The function then allocates a linear texture for output.  

  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
[Xbox Texture Compressor Overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor)  
  


