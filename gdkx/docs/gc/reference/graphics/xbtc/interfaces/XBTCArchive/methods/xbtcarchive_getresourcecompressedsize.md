---
author: sdgmiller
title: "XBTCArchive::GetResourceCompressedSize"
description: "Gets the total compressed size of the streams for a texture."
kindex: XBTCArchive::GetResourceCompressedSize
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetResourceCompressedSize
  
Gets the total compressed size of the streams for a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
int32_t GetResourceCompressedSize(  
         uint32_t ResourceIdx  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*ResourceIdx* &nbsp;&nbsp;  
Type: uint32_t  
  
The zero-based index of the texture.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: int32_t  
  
The total compressed size, in bytes, of the streams for the specified texture; otherwise, -1.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the total compressed size of the streams associated with the specified texture in the XBTC archive. If `ResourceIdx` is set to the index of a texture in the archive, this method returns the sum of the `RelativeOffset` and `CompressedSize` values of the [XBTC_STREAM_INFO](../../../structs/xbtc_stream_info.md) structure for the last stream associated with the specified texture. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns -1. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamInfo](./xbtcarchive_getstreaminfo.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


