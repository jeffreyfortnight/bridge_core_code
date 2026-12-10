---
author: sdgmiller
title: "XBTCGetRelativeStreamIndex(unit32_t,uint32_t)"
description: "Get the index of a stream for a mip-streamed texture from the mip level."
kindex: XBTCGetRelativeStreamIndex
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCGetRelativeStreamIndex(unit32_t,uint32_t)  
  
Get the index of a stream for a mip-streamed texture from the mip level.
  
## Syntax  
  
```cpp
int32_t XBTCGetRelativeStreamIndex(  
         uint32_t MipStreams,  
         uint32_t MipLevel  
)  
```  
  
### Parameters  
  
*MipStreams* &nbsp;&nbsp;  
Type: uint32_t  
  
Number of streamable levels of detail (LODs) after the base texture.   
  
*MipLevel* &nbsp;&nbsp;  
Type: uint32_t  
  
Level of mip resolution.
  
### Return value
Type: int32_t
  
HRESULT success or error code.
  
## Remarks  
  
`XBTCGetRelativeStreamIndex` returns the relative mip-stream index associated with the resource.  
For mip-streaming textures, the base texture is compressed first and each more resolute mip-level is compressed after that.  
This method assumes the texture has dimension `kTexture2D`.
  
For more information about paged textures (SFS), see [XBTCGetRelativeStreamIndex](./xbtcgetrelativestreamindex_2.md).
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).  
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


