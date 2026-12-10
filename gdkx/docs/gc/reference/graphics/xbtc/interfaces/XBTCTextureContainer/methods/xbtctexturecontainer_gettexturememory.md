---
author: sdgmiller
title: "GetTextureMemory"
description: "Gets the base pointer of texture data."
kindex: XBTCTextureContainer::GetTextureMemory
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTextureContainer::GetTextureMemory  

Gets the base pointer of texture data.    

## Syntax  
  
```cpp
ULONG GetTextureMemory(  
)  
```  
  
### Parameters  
  
None.
  
### Return value  
Type: ULONG
  
Pointer to texture data.  
  
## Remarks  
  
`XBTXTextureContainer_GetTextureMemory` gets the base pointer of texture data.  
For more information about `XBTCTextureContainer_GetTextureSize`, see[XBTCTextureContainer_GetTextureSize](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
For more information about `XBTCTextureContainer`, see [XBTCTextureContainer](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTXRefCountedResource](../../XBTCRefCountedResource/xbtcrefcountedresource.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)
  


