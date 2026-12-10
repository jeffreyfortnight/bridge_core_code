---
author: sdgmiller
title: "XGTextureAddressComputer::Release (Xbox One family)"
description: "Decrements the reference count and returns the new value. If the new value is zero, the object is deleted."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.Release
kindex:
- Release method
- XGTextureAddressComputer--Release method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::Release (Xbox One family)  
  
Decrements the reference count and returns the new value. If the new value is zero, the object is deleted.
 

  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
public:
ULONG Release()  
```
  
<a id="ID4E4"></a>
  
### Return value  
Type: ULONG   

The updated reference count.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EJB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


