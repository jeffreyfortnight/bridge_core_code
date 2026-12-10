---
author: sdgmiller
title: "GetSubresourceMemory"
description: "Gets a pointer to the start of a subresource's memory."
kindex: XBTCTextureContainer::GetSubresourceMemory
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCTextureContainer::GetSubresourceMemory  

Gets a pointer to the start of a subresource's memory.    

<a id="syntaxSection"></a>

## Syntax  
  
```cpp
void* GetSubresourceMemory(  
         size_t MipLevel,  
         size_t ArraySlice= 0  
)  
```  
  
<a id="parametersSection"></a>
  
### Parameters
  
*MipLevel* &nbsp;&nbsp;  
Type: size_t  
  
The mip level of the subresource.    
  
*ArraySlice* &nbsp;&nbsp;  
Type: size_t  
  
The size of the slice of the array.
  
<a id="retvalSection"></a>
  
### Return value  
Type: void*
  
Returns a pointer to the start of a subresource's memory.  
  
<a id="remarksSection"></a>
  
## Remarks  
  
`XBTCTextureContainer_GetSubresourceMemory` gets a pointer to the start of a subresource's memory. 
For more information about getting the subresource pitch, see [XBTCTextureContainer_GetSubresourcePitch](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
For more information about getting the subresource size, see [XBTCTextureContainer_GetSubresourceSize](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md).
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also  
  
[XBTCTextureContainer](../gc\reference\graphics\xbtc\interfaces\XBTCTextureContainer/xbtctexturecontainer.md)
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  


