---
author: sdgmiller
title: "XBTC_ARCHIVE_HEADER"
description: "The 16-byte header of an XBTC archive."
kindex: XBTC_ARCHIVE_HEADER
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_ARCHIVE_HEADER
  
The 16-byte header of an XBTC archive.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XBTC_ARCHIVE_HEADER {  
    uint32_t Identifier;  
    uint32_t Version : 8;  
    uint32_t TextureCount : 24;  
    uint64_t DataOffset : 24;  
    uint64_t DataSize : 40;  
} XBTC_ARCHIVE_HEADER  
```
  
<a id="membersSection"></a>
  
### Members
  
*Identifier*  
Type: uint32_t  
  
The FOURCC file identifier of the archive, as a 32-bit unsigned integer created by concatenating four ASCII characters. This value is set to the concatenation of "XBTC".  
  
*Version*  
Type: uint32_t  
  
The format version of the archive.  
  
*TextureCount*  
Type: uint32_t  
  
The number of individual texture descriptions in the archive.  
  
*DataOffset*  
Type: uint64_t  
  
The offset starting position, in bytes, of the data in the archive. This value is set to the size of the header and index in bytes.  
  
*DataSize*  
Type: uint64_t  
  
The size, in bytes, of the data stored in the archive.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by [XBTCArchiveReader](../interfaces/XBTCArchiveReader/xbtcarchivereader.md) instances to identify, open, and parse XBTC archives. Use the [OpenFromFile](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_openfromfile.md) method to open and parse an archive stored as a file. You can also open and parse an archive stored in memory by calling the [OpenFromMemory](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_openfrommemory.md) method and specifying a pointer to the `XBTC_ARCHIVE_HEADER` structure for that archive.  
  
This structure always represents the first 16 bytes of an XBTC archive, and the sum of the values in `DataOffset` and `DataSize` should equal the total size, in bytes, of the archive. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTC_OFFSET_AND_INDEX](../gc/index.md)  
[XBTC_STREAM_INFO](./xbtc_stream_info.md)  
[XBTC_TEXTURE_INFO](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


