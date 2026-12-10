---
author: sdgmiller
title: "XBTCRefCountedResource AddRef"
description: "Increments the refcount and returns the new value."
kindex: XBTCRefCountedResource::XBTCRefCountedResource_AddRef
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCRefCountedResource::XBTCRefCountedResource_AddRef  
  
Increments the refcount and returns the new value.  
  
## Syntax  
  
```cpp
 AddRef(  
)  
```  
  
### Parameters  
  
None.
  
### Return value
  
Type: uint32_t
  
The number of remaining resources.  
  
## Remarks  
  
`XBTCRefCountedResource_AddRef` increments the refcount and returns the new value. 
For more information about releasing a reference, see [XBTCRefCountedResource_Release](../features\graphics\newfeatures\xbtc/xbtc.md).
For more information about texture containers, see [XBTCTextureContainer](../../XBTCTextureContainer/xbtctexturecontainer.md)
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTCRefCountedResource](./xbtcrefcountedresource_xbtcrefcountedresource.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


