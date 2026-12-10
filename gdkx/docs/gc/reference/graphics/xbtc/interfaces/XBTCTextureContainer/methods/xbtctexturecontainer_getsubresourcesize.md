---
author: sdgmiller
title: "GetSubresourceSize"
description: "Gets the memory size of the subresource."
kindex: XBTCTextureContainer::GetSubresourceSize
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTextureContainer::GetSubresourceSize  

Gets the memory size of the subresource. 

## Syntax  
  
```cpp
size_t GetSubresourceSize(  
         size_t MipLevel  
)  
```  
  
### Parameters  
  
*MipLevel* &nbsp;&nbsp;  
Type: size_t  
  
The mip level of the subresource.  
  
### Return value  
Type: size_t
  
Returns the memory size of the subresource.  The returned value will be the same for each array slice.  
  
## Remarks  
  
`XBTCTextureContainer_GetSubresourceSize` gets the memory size of the subresource. 
For more information about getting the subresource size, see [XBTCTextureContainer_GetSubresourceMemory](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
For more information about getting the subresource pitch, see [XBTCTextureContainer_GetSubresourcePitch](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTCTextureContainer](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)
  


