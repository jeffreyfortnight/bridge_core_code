---
author: sdgmiller
title: "XBTCArchive::GetStreamCount"
description: "Gets the number of streams in an archive."
kindex: XBTCArchive::GetStreamCount
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetStreamCount
  
Gets the number of streams in an archive.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
uint32_t GetStreamCount(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.  
  
<a id="retvalSection"></a>
  
### Return value
  
Type: uint32_t  
  
The total number of streams in the XBTC archive.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This method returns the total number of streams in the XBTC archive. You can also use the [GetResourceStreamCount](./xbtcarchive_getresourcestreamcount.md) method to get the number of streams associated with a specified texture in an archive. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[GetStreamInfo](./xbtcarchive_getstreaminfo.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


