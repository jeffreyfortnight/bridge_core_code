---
author: sdgmiller
title: "XBTCArchive::GetResourceStreamDataStart"
description: "Gets the starting byte address of the stream data for a texture."
kindex: XBTCArchive::GetResourceStreamDataStart
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetResourceStreamDataStart
  
Gets the starting byte address of the stream data for a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
uint8_t* GetResourceStreamDataStart(  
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

Type: uint8_t\*
  
The starting byte address for the stream data of the specified texture in the archive, if successful; otherwise, returns `nullptr`.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the byte address for the start of the compressed stream data associated with the specified texture in an XBTC archive. If `ResourceIdx` is set to a value equal to or greater than the number of textures in the archive, this method returns `nullptr`. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetResourceCompressedSize](./xbtcarchive_getresourcecompressedsize.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


