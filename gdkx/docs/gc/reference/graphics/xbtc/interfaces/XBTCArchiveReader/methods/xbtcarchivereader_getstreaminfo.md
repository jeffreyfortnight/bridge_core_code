---
author: sdgmiller
title: "XBTCArchiveReader::GetStreamInfo"
description: "Gets information about a stream in an archive."
kindex: XBTCArchiveReader::GetStreamInfo
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetStreamInfo  

Gets information about a stream in an archive.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
XBTC_STREAM_INFO* GetStreamInfo(  
         uint32_t StreamIdx  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters  
  
*StreamIdx* &nbsp;&nbsp;  
Type: uint32_t  
  
The zero-based index of the stream.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: [XBTC_STREAM_INFO](../../../structs/xbtc_stream_info.md)\*  
  
The `XBTC_STREAM_INFO` structure for the specified stream, if successful; otherwise, `nullptr`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns information about a stream, including its relative offset in the stream data for a texture and its compressed, inflated, and uncompressed data sizes. 
If the value of `StreamIdx` is set to the index of an existing stream, then this method returns an [XBTC_STREAM_INFO](../../../structs/xbtc_stream_info.md) structure that contains information about the stream. If the value of `StreamIdx` is set a value equal to or greater than the number of streams in the archive, this method returns `nullptr`. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTCGetTextureInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCGetTextureOffset](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


