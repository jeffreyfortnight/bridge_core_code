---
author: sdgmiller
title: "XGCreateTextureComputerFromDescriptor (Xbox One family)"
description: "Creates a texture address computer object for the specified texture descriptor."
ms.assetid: M:Windows.Xbox.NativeReference.XGCreateTextureComputerFromDescriptor(XG_DESCRIPTOR_TEXTURE_VIEW,XGTextureAddressComputer@)
kindex: XGCreateTextureComputerFromDescriptor
ms.author: mattlee
ms.topic: reference
edited: 06/25/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGCreateTextureComputerFromDescriptor (Xbox One family)  
  
Creates a texture address computer object for the specified texture descriptor.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGCreateTextureComputerFromDescriptor(
         const XG_DESCRIPTOR_TEXTURE_VIEW *pDescriptor,
         XGTextureAddressComputer **ppComputer
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*pDescriptor* &nbsp;&nbsp;\_In\_  
Type: [XG_DESCRIPTOR_TEXTURE_VIEW*](../structs/xg_descriptor_texture_view.md)  

The texture view descriptor as a pointer to an [XG_DESCRIPTOR_TEXTURE_VIEW*](../structs/xg_descriptor_texture_view.md) structure.  
  
*ppComputer* &nbsp;&nbsp;\_Out\_  
Type: XGTextureAddressComputer**  

Outputs, as a pointer to an [XGTextureAddressComputer](../interfaces/XGTextureAddressComputer/xgtextureaddresscomputer.md) instance, the newly created texture address computer object for the texture descriptor.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

