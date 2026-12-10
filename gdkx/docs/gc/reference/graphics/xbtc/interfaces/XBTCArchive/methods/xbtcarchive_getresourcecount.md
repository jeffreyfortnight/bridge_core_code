---
author: sdgmiller
title: "XBTCArchive::GetResourceCount"
description: "Gets the number of textures in an archive."
kindex: XBTCArchive::GetResourceCount
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetResourceCount
  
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
  
The number of textures in the XBTC archive.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the number of textures in the XBTC archive. You can also use the [GetStreamCount](../features\graphics\newfeatures\xbtc/xbtc.md) method to get the total number of streams in an archive. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetResourceStreamCount](./xbtcarchive_getresourcestreamcount.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


