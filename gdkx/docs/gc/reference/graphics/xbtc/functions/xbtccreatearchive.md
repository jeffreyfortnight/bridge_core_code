---
author: sdgmiller
title: "XBTCCreateArchive"
description: "Creates an XBTC archive."
kindex: XBTCCreateArchive
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCCreateArchive  
  
Creates an XBTC archive.

## Syntax  
  
```cpp
HRESULT XBTCCreateArchive(  
         XBTCArchiveWriter** ppArchive  
)  
```  
  
### Parameters  
  
*ppArchive* &nbsp;&nbsp;\_Out\_  
Type: XBTCArchiveWriter\*\*  
  
A pointer to an `XBTCArchiveWriter` instance.
  

### Return value
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, it returns an HRESULT error code.
  
## Remarks  
  
`XBTCCreateArchive` creates an XBTC archive. 
It returns S_OK if successful; otherwise, it returns an HRESULT error code. 
If you don't provide a pointer, it returns an error. 
For more information about XBTC archive writer, see [XBTCArchiveWriter](../interfaces/XBTCArchiveWriter/xbtcarchivewriter.md).
For more information about XBTC archives, see [Xbox Texture Compressor (XBTC)](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbox-texture-compressor). 
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


