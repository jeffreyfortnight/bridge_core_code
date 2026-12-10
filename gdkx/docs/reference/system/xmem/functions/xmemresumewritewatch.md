---
author: M-Stahl
title: "XMemResumeWriteWatch"
description: "Informs XMem that the caller is ready to resume write-tracking after it has been suspended by a PIX GPU capture."
kindex: XMemResumeWriteWatch
ms.author: dannych
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# XMemResumeWriteWatch  

Informs XMem that the caller is ready to resume write-tracking after it has been suspended by a PIX GPU capture.

## Syntax  
  
```cpp
BOOL XMemResumeWriteWatch(  
)  
```  
  
  
### Return value
Type: BOOL
  
FALSE when a PIX GPU capture is active and write-tracking cannot be resumed.

### Remarks

See remarks of [XMemGetWriteWatch](./xmemgetwritewatch.md) for more information on the interaction of PIX GPU captures and write-tracking.

## Requirements  
  
**Header:** xmem.h
  
**Library:** xmem.lib
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles
  
## See also  
[xmem](../reference\system\xmem/xmem_members.md)  
  
  


