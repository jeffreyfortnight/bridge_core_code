---
author: sdgmiller
title: "XBTCArchiveWriter (Interface contents)"
description: "Contains methods for writing an archive to a file."
kindex: XBTCArchiveWriter
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchiveWriter  
  
Contains methods for writing an archive to a file.
  
## Syntax  
  
```cpp  
class XBTCArchiveWriter : public XBTCArchive  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [WriteArchiveToFile](./methods/xbtcarchivewriter_writearchivetofile.md) | Saves archive contents to a file. |  
  
  
## Remarks  
  
This class contains methods for writing an archive to a file. 
The `XBTCArchive` class is the base class for the [XBTCArchiveReader](../XBTCArchiveReader/xbtcarchivereader.md) and [XBTCArchiveWriter](../gc\reference\graphics\xbtc\interfaces\XBTCArchiveWriter\methods/xbtcarchivewriter_writearchivetofile.md) classes. 
For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


