---
author: sdgmiller
title: "XBTC_OFFSET_AND_INDEX"
description: "Information about the stream data for a texture in an archive."
kindex: XBTC_OFFSET_AND_INDEX
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_OFFSET_AND_INDEX
  
Information about the stream data for a texture in an archive.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XBTC_OFFSET_AND_INDEX {  
    uint64_t BaseOffset : 40;  
    uint64_t NextIndex : 24;  
} XBTC_OFFSET_AND_INDEX  
```
  
<a id="membersSection"></a>
  
### Members
  
*BaseOffset*  
Type: uint64_t  
  
The base offset into the data chunk for the texture.  
  
*NextIndex*  
Type: uint64_t  
  
The base stream index of the next texture.  
  
<a id="remarksSection"></a>
  
## Remarks
  
Use the [GetTextureOffset](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_gettextureoffset.md) method of an [XBTCArchiveReader](../interfaces/XBTCArchiveReader/xbtcarchivereader.md) instance to access this structure for a specified texture in an archive.  
  
Use this structure to determine which compressed streams map to a texture, with `BaseOffset` representing the 40-bit seek offset to the start of the stream data for the current texture and `NextIndex` representing the base stream index for the next texture. The `NextIndex` value of the last texture in an archive indicates the total number of streams in the archive. The `RelativeOffset` value from the [XBTC_STREAM_INFO](./xbtc_stream_info.md) structure for a stream is relative to the `BaseOffset` value of this structure for that stream's texture. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTC_ARCHIVE_HEADER](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC_STREAM_INFO](./xbtc_stream_info.md)  
[XBTC_TEXTURE_INFO](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


