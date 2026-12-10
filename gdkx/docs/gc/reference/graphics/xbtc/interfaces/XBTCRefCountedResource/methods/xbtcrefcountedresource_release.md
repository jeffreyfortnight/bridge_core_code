---
author: sdgmiller
title: "XBTCRefCountedResource Release"
description: "Decrements the refcount and returns the new value. If the new value is 0, the object is deleted."
kindex: XBTCRefCountedResource::XBTCRefCountedResource_Release
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCRefCountedResource::XBTCRefCountedResource_Release  
  
Decrements the refcount and returns the new value. If the new value is 0, the object is deleted.
  
## Syntax  
  
```cpp
 Release(  
)  
```  
  
### Parameters  
  
None.  
  
### Return value
  
Type: uint32_t
  
The number of remaining resources.  
  
## Remarks  
  
`XBTCRefCountedResource_Release` decrements the refcount and returns the new value.  If the new value is 0, the object is deleted.  
For more information about adding a reference, see [XBTCRefCountedResource_AddRef](../features\graphics\newfeatures\xbtc/xbtc.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTCRefCountedResource](./xbtcrefcountedresource_xbtcrefcountedresource.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


