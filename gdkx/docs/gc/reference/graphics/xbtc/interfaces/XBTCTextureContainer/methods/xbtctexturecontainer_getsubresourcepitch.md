---
author: sdgmiller
title: "GetSubresourcePitch"
description: "Gets the row pitch of the subresource."
kindex: XBTCTextureContainer::GetSubresourcePitch
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTextureContainer::GetSubresourcePitch  

Gets the row pitch of the subresource.    

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
size_t GetSubresourcePitch(  
         size_t MipLevel  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*MipLevel* &nbsp;&nbsp;  
Type: size_t  
  
The mip level of the subresource.    
  
  
<a id="retvalSection"></a>
  
### Return value  
Type: size_t
  
Returns the row pitch of the subresource.  The returned value will be the same for each array slice.
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCTextureContainer_GetSubresourcePitch` gets the row pitch of the subresource.
For more information about getting the subresource memory, see [XBTCTextureContainer_GetSubresourceMemory](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
For more information about getting the subresource size, see [XBTCTextureContainer_GetSubresourceSize](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
  
<a id="requirementsSection"></a>

## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
## See also  
  
[XBTCTextureContainer](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)    


