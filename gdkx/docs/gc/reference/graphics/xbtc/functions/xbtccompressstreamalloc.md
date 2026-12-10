---
author: sdgmiller
title: "XBTCCompressStreamAlloc"
description: "Creates and allocates a texture container for a compressed stream from an uncompressed stream."
kindex: XBTCCompressStreamAlloc
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCompressStreamAlloc  
  
Creates and allocates a texture container for a compressed stream from an uncompressed stream.
  
## Syntax  
  
```cpp
HRESULT XBTCCompressStreamAlloc(  
         size_t* pCompressedSize,  
         size_t* pInflatedSize,  
         void** ppCompressedStream,  
         const void* pUncompressedStream,  
         size_t UncompressedSize,  
         DXGI_FORMAT Format,  
         XBTC_COMPRESSION_FLAGS Flags  
)  
```  
  
### Parameters  
  
*pCompressedSize* &nbsp;&nbsp;\_Out\_  
Type: size_t\*  
  
Resultant size after compression.    
  
*pInflatedSize* &nbsp;&nbsp;\_Out\_  
Type: size_t\*  
  
Size of stream prior to Deflate().    
  
*ppCompressedStream* &nbsp;&nbsp;\_Out\_  
Type: void\*\*  
  
Pointer to the compressed stream.
  
*pUncompressedStream* &nbsp;&nbsp;\_In\_reads\_bytes\_(UncompressedSize)  
Type: void\*  
  
Pointer to the uncompressed stream.
  
*UncompressedSize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Size, in bytes, of the uncompressed stream.    
  
*Format* &nbsp;&nbsp;\_In\_  
Type: DXGI_FORMAT  
  
Texture format (for BCPack).    
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md)  
  
Compression options.    
  
  
### Return value
Type: HRESULT
  
Returns E_FAIL if the stream is incompressible.  
  
## Remarks  
  
`XBTCCompressStreamAlloc` compresses a single texture stream. When you are done with the compressed stream, call [XBTCFreeCompressedStream](./xbtcfreecompressedstream.md) to free the allocated resources.
You must provide a destination buffer at least as large as *UncompressedSize*.  
For more information about compression settings, see [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md).  
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).  
For more information about XBTC members, see [XBTC](../features\graphics\newfeatures\xbtc/xbtc.md).  
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


