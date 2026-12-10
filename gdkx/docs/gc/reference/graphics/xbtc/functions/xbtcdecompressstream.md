---
author: sdgmiller
title: "XBTCDecompressStream"
description: "Creates a decompressed stream from a compressed stream and writes to pre-allocated memory."
kindex: XBTCDecompressStream
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCDecompressStream  
  
Creates a decompressed stream from a compressed stream and writes to pre-allocated memory.
  

## Syntax  
  
```cpp
HRESULT XBTCDecompressStream(  
         void* pUncompressedStream,  
         const void* pCompressedStream,  
         size_t CompressedSize,  
         size_t InflatedSize,  
         size_t UncompressedSize,  
         DXGI_FORMAT Format  
)  
```  
  
### Parameters  
  
*pUncompressedStream* &nbsp;&nbsp;\_Out\_writes\_bytes\_(UncompressedSize)  
Type: void\*  
  
Pointer to the uncompressed stream.
  
*pCompressedStream* &nbsp;&nbsp;\_In\_reads\_bytes\_(CompressedSize)  
Type: void\*  
  
Pointer to the compressed stream.
  
*CompressedSize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Size, in bytes, of the compressed stream.  
  
*InflatedSize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
The length, in bytes, of the stream after BCPack().  
  
*UncompressedSize* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
The length, in bytes, of the uncompressed stream. 
  
*Format* &nbsp;&nbsp;\_In\_  
Type: DXGI_FORMAT  
  
Texture format for BCPack().    
  
### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.  
  
## Remarks  
  
`XBTCDecompressStream` creates decompressed stream from a compressed stream. This method does not allocate the decompressed stream's memory. Because the uncompressed size is already known, it is assumed the caller has already allocated the memory.
For more information about decompressing a texture, see [XBTCDecompressTexture](../features\graphics\newfeatures\xbtc/xbtc.md).
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


