---
author: sdgmiller
title: "XBTCArchiveReader::GetResourceBaseStreamIndex"
description: "Gets the first stream index associated with a texture."
kindex: XBTCArchiveReader::GetResourceBaseStreamIndex
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceBaseStreamIndex
  
Gets the first stream index associated with a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
int32_t GetResourceBaseStreamIndex(  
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

Type: int32_t  
  
Returns the first stream index for the specified texture, if successful; otherwise, returns -1.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the index of the first stream associated with the specified texture in the XBTC archive. If `ResourceIdx` is set to 0, representing the first texture in the archive, then this method returns 0; otherwise, it returns the `NextIndex` value of the [XBTC_OFFSET_AND_INDEX](../../../structs/xbtc_offset_and_index.md) structure for the previous texture in the archive. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns -1.  
  
You can use this value with the [GetStreamInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md) method to get the [XBTC_STREAM_INFO](../../../structs/xbtc_stream_info.md) structure for that stream. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamCount](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


