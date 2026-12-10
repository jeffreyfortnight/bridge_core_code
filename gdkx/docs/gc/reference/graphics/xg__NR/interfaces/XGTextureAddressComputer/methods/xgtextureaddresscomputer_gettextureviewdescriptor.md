---
author: sdgmiller
title: "XGTextureAddressComputer::GetTextureViewDescriptor (Xbox One family)"
description: "Returns the texture view descriptor for the specified plane."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetTextureViewDescriptor(UINT32,XG_DESCRIPTOR_TEXTURE_VIEW@)
kindex:
- GetTextureViewDescriptor method
- XGTextureAddressComputer--GetTextureViewDescriptor method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetTextureViewDescriptor (Xbox One family)  
  
Returns the texture view descriptor for the specified plane.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT GetTextureViewDescriptor(
         UINT32 PlaneIndex,
         XG_DESCRIPTOR_TEXTURE_VIEW *pDescriptor
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*PlaneIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The index number of the plane.  
  
*pDescriptor* &nbsp;&nbsp;\_Out\_  
Type: [XG_DESCRIPTOR_TEXTURE_VIEW*](../../../structs/xg_descriptor_texture_view.md)  

The descriptor texture view as a pointer to an [XG_DESCRIPTOR_TEXTURE_VIEW](../../../structs/xg_descriptor_texture_view.md) structure.  
  
<a id="ID4EP"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes). If the function fails because the specified plane cannot be described with a descriptor, the return value is set to **E_INVALIDARG**.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EKB"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


