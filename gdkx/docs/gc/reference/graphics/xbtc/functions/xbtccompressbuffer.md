---
author: sdgmiller
title: "XBTCCompressBuffer"
description: "Compresses a buffer with arbitrary data and appends it to the archive."
kindex: XBTCCompressBuffer
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCompressBuffer  

Compresses a buffer with arbitrary data and appends it to the archive.  

## Syntax  
  
```cpp
HRESULT XBTCCompressBuffer(  
         XBTCArchiveWriter* pArchive,  
         XBTC_COMPRESSION_STATS* pStats,  
         const XBTCTextureContainer* pBufferContainer,  
         XBTC_COMPRESSION_FLAGS Flags  
)  
```  
  
### Parameters  
  
*pArchive* &nbsp;&nbsp;\_Inout\_  
Type: [XBTCArchiveWriter](../interfaces/XBTCArchiveWriter/xbtcarchivewriter.md)*  
  
Destination archive to append the compressed buffer.  
  
*pStats* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XBTC_COMPRESSION_STATS](../structs/xbtc_compression_stats.md)*  
  
Returned information about the compressed size and compression ratio.  
  
*pBufferContainer* &nbsp;&nbsp;\_In\_  
Type: [XBTCTextureContainer](../interfaces/XBTCTextureContainer/xbtctexturecontainer.md)*  
  
The user-supplied, uncompressed buffer data.  Use [XBTCCreateBuffer](../features\graphics\newfeatures\xbtc/xbtc.md) to allocate a container for the data stream.  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [XBTC_COMPRESSION_FLAGS](../enums/xbtc_compression_flags.md)  
  
Compression options.
  
### Return value
Type: HRESULT
  
Possible return values include S_OK and E_INVALIDARG.
  
## Remarks  
  
An incompressible buffer will return S_OK. The buffer was compressed if pStats->CompressedSize < pStats->UncompressedSize.  

Only Deflate compression is applied to buffers.  

It is possible to disable compression entirely by specifying XBTC_COMPRESSION_DISABLE_ALL in *Flags* in order to insert user-readable metadata in the archive.  

For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).  
For more information about XBTC members, see [XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md).  
  
## Requirements  
  
**Header:** XBTC.h
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  

  
  


