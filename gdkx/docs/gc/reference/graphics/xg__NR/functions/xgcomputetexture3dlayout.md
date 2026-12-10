---
author: sdgmiller
title: "XGComputeTexture3DLayout (Xbox One family)"
description: "Computes the hardware layout for a 3D texture."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeTexture3DLayout(XG_TEXTURE3D_DESC,XG_RESOURCE_LAYOUT@)
kindex: XGComputeTexture3DLayout
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeTexture3DLayout (Xbox One family)  
  
Computes the hardware layout for a 3D texture.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGComputeTexture3DLayout(
         const XG_TEXTURE3D_DESC *pDesc,
         XG_RESOURCE_LAYOUT *pLayout
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_TEXTURE3D_DESC*](../structs/xg_texture3d_desc.md)  

\[in\] A 3D texture's description as a pointer to an [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md) structure.  
  
*pLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_RESOURCE_LAYOUT*](../structs/xg_resource_layout.md)  

\[out\] The hardware layout as a pointer to an [XG_RESOURCE_LAYOUT](../structs/xg_resource_layout.md) structure.  
  
<a id="ID4E3"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
Returns E_INVALIDARG in the following cases:  
  
  * *pDesc* or *pLayout* is null.  
  * **XG_TEXTURE3D_DESC.Usage** is XG_USAGE_DYNAMIC. Offline resources are not allowed to have dynamic usage.  
  * **XG_TEXTURE3D_DESC.Pitch** is not 0.  
  * **XG_TEXTURE3D_DESC.Usage** is XG_USAGE_STAGING, and **XG_TEXTURE3D_DESC.TileMode** is not XG_TILE_MODE_LINEAR. Only linear tiling modes are supported with staging resources.  
  * The **XG_TEXTURE3D_DESC** flags are invalid.  
  
<a id="remarks"></a>
  
## Remarks  
  
If you only need to compute a layout and don't need to use any other feature of a texture computer, then don't create a texture computer but use this convenience function. The function internally creates a texture computer, calls [XGTextureAddressComputer::GetResourceLayout method](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcelayout.md), and then releases the texture computer.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

