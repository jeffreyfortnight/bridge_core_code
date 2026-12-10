---
author: sdgmiller
title: "XBTCArchiveReader::Close"
description: "Closes the archive reader."
kindex: XBTCArchiveReader::Close
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveReader::Close
  
Closes the archive reader.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
void Close(  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
None.
  
<a id="retvalSection"></a>
  
### Return value
  
Type: void  
  
None.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
This method releases all texture, stream, and internal memory resources allocated by an `XBTCArchiveReader` instance. You can explicitly call this method to free memory or to reuse the instance. This method is automatically called when an `XBTCArchiveReader` instance is destroyed. For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[OpenFromFile](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveReader/xbtcarchivereader.md)  
[OpenFromMemory](./xbtcarchivereader_openfrommemory.md)  
[XBTCArchiveReader](./xbtcarchivereader_xbtcarchivereader.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


