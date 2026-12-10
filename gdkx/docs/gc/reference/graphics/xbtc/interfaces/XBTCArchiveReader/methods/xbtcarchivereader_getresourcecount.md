---
author: sdgmiller
title: "XBTCArchiveReader::GetResourceCount"
description: "Gets the number of textures in an archive."
kindex: XBTCArchiveReader::GetResourceCount
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::GetResourceCount
  
Gets the number of textures in an archive.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
uint32_t GetResourceCount(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.
  
<a id="retvalSection"></a>
  
### Return value
  
Type: uint32_t  
  
The number of textures in the archive.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the total number of textures contained in an XBTC archive. You can also use the [GetStreamCount](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md) method to get the total number of compressed streams in an archive. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetTextureInfo](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


