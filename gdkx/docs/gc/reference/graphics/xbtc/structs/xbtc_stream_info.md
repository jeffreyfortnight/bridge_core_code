---
author: sdgmiller
title: "XBTC_STREAM_INFO"
description: "Information about a compressed stream in a resource."
kindex: XBTC_STREAM_INFO
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_STREAM_INFO
  
Information about a compressed stream in a resource.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XBTC_STREAM_INFO {  
    uint32_t RelativeOffset;  
    uint32_t CompressedSize;  
    uint32_t InflatedSize;  
    uint32_t UncompressedSize;  
} XBTC_STREAM_INFO  
```
  
<a id="membersSection"></a>
  
### Members
  
*RelativeOffset*  
Type: uint32_t  
  
The relative offset to the start of the stream.  
  
*CompressedSize*  
Type: uint32_t  
  
The length, in bytes, of the compressed stream after the stream is compressed.  
  
*InflatedSize*  
Type: uint32_t  
  
The length, in bytes, of the stream after inflation by the Deflate algorithm.  
  
*UncompressedSize*  
Type: uint32_t  
  
The length, in bytes, of the uncompressed stream after both decompression and inflation by the BCPack and Deflate algorithms, respectively.  
  
<a id="remarksSection"></a>
  
## Remarks
  
Use the [GetStreamInfo](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_getstreaminfo.md) method of an [XBTCArchiveReader](../interfaces/XBTCArchiveReader/xbtcarchivereader.md) instance to access this structure for a specified texture in an archive.  
  
Use this structure to locate the relative offset to the start of a stream, as well as the expected compressed, inflated, and uncompressed sizes of that stream, in a texture. The `RelativeOffset` value from this structure for a stream is relative to the `BaseOffset` value of the [XBTC_OFFSET_AND_INDEX](../gc/index.md) structure for that stream's texture.  
  
The values of `CompressedSize`, `InflatedSize`, and `UncompressedSize` vary depending on the compression algorithms, if any, applied to the stream. You can determine whether a stream was compressed with the BCPack or Deflate algorithms by comparing the three values. The following table describes how these values vary by compression algorithm:  
  
| Algorithms | Results |  
| --------- | ------- |  
| None | The stream is not compressed.<br/>`CompressedSize`, `InflatedSize`, and `UncompressedSize` are set to the size, in bytes, of the uncompressed stream. |  
| BCPack only | The stream is compressed with the BCPack algorithm.<br/>`CompressedSize` and `InflatedSize` are set to the size, in bytes, of the compressed stream. `UncompressedSize` is set to the size of the uncompressed stream. |  
| Deflate only | The stream is compressed with the Deflate algorithm.<br/>`CompressedSize` is set to the size, in bytes, of the compressed stream. `InflatedSize` and `UncompressedSize` are set to the size of the uncompressed stream. |  
| BCPack and Deflate | The stream is compressed first with the BCPack algorithm, then the results are compressed with the Deflate algorithm.<br/>`CompressedSize` is set to the size, in bytes, of the compressed stream after both BCPack and Deflate algorithms are used. `InflatedSize` is set to the size of the stream after just the BCPack algorithm is used. `UncompressedSize` is set to the size of the uncompressed stream. |  
  
For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTC_ARCHIVE_HEADER](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC_OFFSET_AND_INDEX](../gc/index.md)  
[XBTC_TEXTURE_INFO](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


