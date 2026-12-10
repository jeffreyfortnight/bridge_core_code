---
author: sdgmiller
title: "XBTCCompressStream"
description: "Compresses a single texture stream."
kindex: XBTCCompressStream
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCompressStream  
  
Compresses a single texture stream.  

## Syntax  
  
```cpp
HRESULT XBTCCompressStream(  
         size_t* pCompressedSize,  
         size_t* pInflatedSize,  
         void* pCompressedStream,  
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
  
Size, in bytes, of stream prior to Deflate().    
  
*pCompressedStream* &nbsp;&nbsp;\_Out\_writes\_bytes\_(UncompressedSize)  
Type: void\*  
  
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
  
Compression option.    
  
  
### Return value
  
Type: HRESULT
  
Returns E_FAIL if the stream is incompressible.  
  
## Remarks  
  
`XBTCCompressStream` compresses a single texture stream.  
For more information about compression settings, see [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md).
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
For more information about XBTC members, see [XBTC](../features\graphics\newfeatures\xbtc/xbtc.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


