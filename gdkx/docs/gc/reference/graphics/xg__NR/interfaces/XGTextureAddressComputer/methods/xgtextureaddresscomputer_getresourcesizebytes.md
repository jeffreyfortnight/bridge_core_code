---
author: sdgmiller
title: "XGTextureAddressComputer::GetResourceSizeBytes (Xbox One family)"
description: "Gets the resource size, in bytes."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetResourceSizeBytes
kindex:
- GetResourceSizeBytes method
- XGTextureAddressComputer--GetResourceSizeBytes method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetResourceSizeBytes (Xbox One family)  
  
Gets the resource size, in bytes.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
UINT64 GetResourceSizeBytes(  
)  
```
  
<a id="ID4EP"></a>
  
### Return value  
Type: UINT64  

The resource size, in bytes.  
  
<a id="remarks"></a>
  
## Remarks  
  
Calling this helper method is equivalent to calling [XGTextureAddressComputer::GetResourceLayout](../gc\reference\graphics\xg__NR\interfaces\XGTextureAddressComputer/xgtextureaddresscomputer.md) and getting the *SizeBytes* parameter from that layout.    
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EGB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


