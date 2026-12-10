---
author: sdgmiller
title: "XBTC_COMPRESSION_FLAGS"
description: "Represents the available texture compression options."
kindex: XBTC_COMPRESSION_FLAGS
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_COMPRESSION_FLAGS  
  
Represents the available texture compression options.  
  
## Syntax  
  
```cpp
enum XBTC_COMPRESSION_FLAGS    
{  
    XBTC_COMPRESSION_NONE = 0x0,  
    XBTC_COMPRESSION_DISABLE_DEFLATE = 0x1,  
    XBTC_COMPRESSION_DISABLE_BCPACK = 0x2,  
    XBTC_COMPRESSION_DISABLE_ALL = 0x3,  
    XBTC_COMPRESSION_USE_SLOW_DEFLATE = 0x4  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| XBTC_COMPRESSION_NONE | Try both codecs and keep the best result.   |  
| XBTC_COMPRESSION_DISABLE_DEFLATE | Disable the data-generic Deflate codec.   |  
| XBTC_COMPRESSION_DISABLE_BCPACK | Disable the texture-specific BCPack codec.   |  
| XBTC_COMPRESSION_DISABLE_ALL | Disable all compression.   |  
| XBTC_COMPRESSION_USE_SLOW_DEFLATE | Better compression with slower search.   |  
  
## Remarks  
  
`XBTC_COMPRESSION_FLAGS` is used to set texture compression options.
  
The following functions use this enumeration:

* [XBTCCompressStream](../functions/xbtccompressstream.md)
* [XBTCCompressStreamAlloc](../functions/xbtccompressstreamalloc.md)
* [XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md)
* [XBTCCompressTexture](../functions/xbtccompresstexture.md)
  
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
For more information about XBTC members, see [XBTC](../features\graphics\newfeatures\xbtc/xbtc.md).

## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles    
  
## See also  
  
[XBTCCompressStream](../functions/xbtccompressstream.md)
[XBTCCompressStreamAlloc](../functions/xbtccompressstreamalloc.md)
[XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md)
[XBTCCompressTexture](../functions/xbtccompresstexture.md)

  


