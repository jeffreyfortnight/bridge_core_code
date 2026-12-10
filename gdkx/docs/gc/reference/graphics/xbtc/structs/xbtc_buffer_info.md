---
author: sdgmiller
title: "XBTC_BUFFER_INFO"
description: "Description of a buffer in the archive."
kindex: XBTC_BUFFER_INFO
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_BUFFER_INFO  

Description of a buffer in the archive.      

## Syntax  
  
```cpp
typedef struct XBTC_BUFFER_INFO {  
    uint64_t Format : 8;  
    uint64_t SizeBytes : 40;  
    uint64_t Reserved : 16;  
} XBTC_BUFFER_INFO  
```
  
### Members  
  
*Format*  
Type: uint64_t  
  
Must be DXGI_FORMAT_UNKNOWN.  
  
*SizeBytes*  
Type: uint64_t  
  
Size of buffer in bytes.  
  
*Reserved*  
Type: uint64_t  
  
Reserved for future use.  
  
## Remarks  
  
This structure aliases with [XBTC_TEXTURE_INFO](../features\graphics\newfeatures\xbtc/xbtc.md).  When Format is DXGI_FORMAT_UNKNOWN, the information refers to a buffer rather than a texture. Buffers need not be tiled or detiled.  
  
## Requirements  
  
**Header:** XBTC.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
[Xbox Texture Compressor Overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor)  

  
  


