---
author: sdgmiller
title: "XBTCArchiveReader::GetResourceCompressedSize"
description: "Gets the total size of the compressed streams for a texture."
kindex: XBTCArchiveReader::GetResourceCompressedSize
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceCompressedSize
  
Gets the total size of the compressed streams for a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
int32_t GetResourceCompressedSize(  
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
  
The total size, in bytes, of the compressed streams for the specified texture; otherwise, -1.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the total size of the compressed streams associated with the specified texture in the XBTC archive. If `ResourceIdx` is set to the index of a texture in the archive, this method returns the sum of the `RelativeOffset` and `CompressedSize` values of the [XBTC_STREAM_INFO](../../../structs/xbtc_stream_info.md) structure for the last stream associated with the specified texture. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns -1. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


