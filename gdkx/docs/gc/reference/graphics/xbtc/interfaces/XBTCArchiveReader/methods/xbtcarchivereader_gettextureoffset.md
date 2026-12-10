---
author: sdgmiller
title: "XBTCArchiveReader::GetTextureOffset"
description: "Gets information about stream data for a texture in an archive, including the base offset for the stream data and the index of the first stream for the next texture."
kindex: XBTCArchiveReader::GetTextureOffset
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetTextureOffset  
  
Gets information about stream data for a texture in an archive, including the base offset for the stream data and the index of the first stream for the next texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
XBTC_OFFSET_AND_INDEX* GetTextureOffset(  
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
  
Type: [XBTC_OFFSET_AND_INDEX](../../../structs/xbtc_offset_and_index.md)\*  
  
The `XBTC_OFFSET_AND_INDEX` structure for the specified texture, if successful; otherwise, `nullptr`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns information about the stream data associated with a texture, including the base offset for the stream data and the index of the first stream for the next texture. If the value of `ResourceIdx` is set to the index of an existing texture, then this method returns an [XBTC_OFFSET_AND_INDEX](../../../structs/xbtc_texture_info.md) structure that contains information about the stream data for the texture. If the value of `ResourceIdx` is set a value equal to or greater than the number of textures in the archive, this method returns `nullptr`. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[GetTextureInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  


