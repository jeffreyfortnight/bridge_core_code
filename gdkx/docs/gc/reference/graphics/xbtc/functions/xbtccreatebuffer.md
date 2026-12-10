---
author: sdgmiller
title: "XBTCCreateBuffer"
description: "Creates a generic data container."
kindex: XBTCCreateBuffer
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCreateBuffer  

Creates a generic data container.  This is equivalent to creating a 1D texture without mipmaps but skips the tiling requirement prior to compression.    

## Syntax  
  
```cpp
HRESULT XBTCCreateBuffer(  
         XBTCTextureContainer** ppBuffer,  
         SIZE_T SizeInBytes  
)  
```  
  
### Parameters  
  
*ppBuffer* &nbsp;&nbsp;\_Out\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)**  
  
On success returns a pointer to the created buffer.    
  
*SizeInBytes* &nbsp;&nbsp;\_In\_  
Type: SIZE_T  
  
Size in bytes of the buffer to create.
  
  
### Return value
Type: HRESULT
  
Returns S_OK if successful; otherwise, it returns an HRESULT error code.  
  
  
## Requirements  
  
**Header:** XBTC.h
  
**Supported Platforms**: Xbox Series consoles
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
[Xbox Texture Compressor Overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor)  

  
  


