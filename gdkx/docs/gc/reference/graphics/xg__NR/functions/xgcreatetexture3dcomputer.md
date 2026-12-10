---
author: sdgmiller
title: "XGCreateTexture3DComputer (Xbox One family)"
description: "Creates a texture address computer object for the specified 3D texture description."
ms.assetid: M:Windows.Xbox.NativeReference.XGCreateTexture3DComputer(XG_TEXTURE3D_DESC,XGTextureAddressComputer@)
kindex: XGCreateTexture3DComputer
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGCreateTexture3DComputer (Xbox One family)  
  
Creates a texture address computer object for the specified 3D texture description.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGCreateTexture3DComputer(
         const XG_TEXTURE3D_DESC *pDesc,
         XGTextureAddressComputer **ppComputer
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_TEXTURE3D_DESC*](../structs/xg_texture3d_desc.md)  

A 3D texture's description as a pointer to an [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md) structure.  
  
*ppComputer* &nbsp;&nbsp;\_Out\_  
Type: XGTextureAddressComputer**  

A computed texture layout as a pointer to an [XGTextureAddressComputer](../interfaces/XGTextureAddressComputer/xgtextureaddresscomputer.md) structure.  
  
<a id="ID4E3"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
Returns E_INVALIDARG in the following cases:  
  
  * **XG_TEXTURE3D_DESC.Usage** is XG_USAGE_DYNAMIC. Offline resources are not allowed to have dynamic usage.  
  * **XG_TEXTURE3D_DESC.Pitch** is not 0.  
  * **XG_TEXTURE3D_DESC.Usage** is XG_USAGE_STAGING, and **XG_TEXTURE3D_DESC.TileMode** is not XG_TILE_MODE_LINEAR. Only linear tiling modes are supported with staging resources.  
  * The **XG_TEXTURE3D_DESC** flags are invalid.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

