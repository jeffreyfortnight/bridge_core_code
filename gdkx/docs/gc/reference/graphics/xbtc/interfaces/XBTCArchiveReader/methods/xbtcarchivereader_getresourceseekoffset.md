---
author: sdgmiller
title: "GetResourceSeekOffset"
description: "Gets the seek offset of the stream data for a texture."
kindex: XBTCArchiveReader::GetResourceSeekOffset
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceSeekOffset
  
Gets the seek offset of the stream data for a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
int64_t GetResourceSeekOffset(  
         uint32_t ResourceIdx  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*ResourceIdx*  
Type: uint32_t  
  
The zero-based index of the texture.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: int64_t  
  
The seek offset value from the start of the file, in bytes, for the stream data of the specified texture, if successful; otherwise, returns -1.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the seek offset value, from the start of the XBTC archive, of the stream data for the specified texture. The seek offset value is always a multiple of 16 bytes, because the decompression hardware requires that seek offsets are aligned on a 16-byte boundary. If `ResourceIdx` is set to the index of a texture in the archive, this method returns the sum of the `DataOffset` value of the [XBTC_ARCHIVE_HEADER](../../../structs/xbtc_archive_header.md) structure for the archive and the `BaseOffset` value of the [XBTC_OFFSET_AND_INDEX](../../../structs/xbtc_offset_and_index.md) structure for the specified texture. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns -1. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetTextureOffset](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


