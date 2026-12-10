---
author: sdgmiller
title: "XGTextureAddressComputer::GetResourceSizePages (Xbox One family)"
description: "Gets the resource size as the number of pages."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetResourceSizePages
kindex:
- GetResourceSizePages method
- XGTextureAddressComputer--GetResourceSizePages method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetResourceSizePages (Xbox One family)  
  
Gets the resource size as the number of pages.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
UINT64 GetResourceSizePages(  
)  
```
  
<a id="ID4EP"></a>
  
### Return value  
Type: UINT64  

The resource size as the number of pages.  
  
<a id="remarks"></a>
  
## Remarks  
  
This helper method uses 64KB pages to align the result of GetResourceSizeBytes to the next page size.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EAB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


