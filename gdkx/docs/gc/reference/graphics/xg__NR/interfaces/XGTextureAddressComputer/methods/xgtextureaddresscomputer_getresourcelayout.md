---
author: sdgmiller
title: "XGTextureAddressComputer::GetResourceLayout (Xbox One family)"
description: "Returns the value of XG_RESOURCE_LAYOUT computed for this texture resource."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetResourceLayout(XG_RESOURCE_LAYOUT@)
kindex:
- GetResourceLayout method
- XGTextureAddressComputer--GetResourceLayout method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetResourceLayout (Xbox One family)  
  
Returns the value of XG_RESOURCE_LAYOUT computed for this texture resource.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT GetResourceLayout(
         XG_RESOURCE_LAYOUT *pLayout
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*pLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_RESOURCE_LAYOUT*](../../../structs/xg_resource_layout.md)  

The resource layout computed for this texture resource, as a pointer to an [XG_RESOURCE_LAYOUT](../../../structs/xg_resource_layout.md) structure.  
  
<a id="ID4E4"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4ETB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


