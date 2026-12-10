---
author: sdgmiller
title: "XBTCFreeCompressedStream"
description: "Frees the memory allocated to hold a compressed stream."
kindex: XBTCFreeCompressedStream
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCFreeCompressedStream  

Frees the memory allocated to hold a compressed stream.    

## Syntax  
  
```cpp
void XBTCFreeCompressedStream(  
         void* pCompressedStream  
)  
```  
  
### Parameters  
  
*pCompressedStream* &nbsp;&nbsp;\_In\_  
Type: void*  
  
The compressed stream to free memory for.    
  
  
### Return value
Type: void
  
None  
  
## Remarks  

*XBTCFreeCompressedStream* is used to free resources allocated by [XBTCCompressStreamAlloc](../features\graphics\newfeatures\xbtc/xbtc.md).  
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
[Xbox Texture Compressor Overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor)  

  
  


