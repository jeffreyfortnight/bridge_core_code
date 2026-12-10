---
author: sdgmiller
title: "XGComputeTexture1DLayout (Xbox One family)"
description: "Computes the hardware layout for a 1D texture."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeTexture1DLayout(XG_TEXTURE1D_DESC,XG_RESOURCE_LAYOUT@)
kindex: XGComputeTexture1DLayout
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeTexture1DLayout (Xbox One family)  
  
Computes the hardware layout for a 1D texture.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGComputeTexture1DLayout(
         const XG_TEXTURE1D_DESC *pDesc,
         XG_RESOURCE_LAYOUT *pLayout
)  
```
  
<a id="ID4EU"></a>
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [XG_TEXTURE1D_DESC*](../structs/xg_texture1d_desc.md)  

A 1D texture's description as a pointer to an [XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md) structure.  
  
*pLayout* &nbsp;&nbsp;\_Out\_  
Type: [XG_RESOURCE_LAYOUT*](../structs/xg_resource_layout.md)  

The hardware layout as a pointer to an [XG_RESOURCE_LAYOUT](../structs/xg_resource_layout.md) structure.  
  
<a id="ID4E3"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
Use this convenience function instead of creating a texture computer when you only need to compute a layout and you don't need to use ony of the other features of a texture computer. This function internally creates a texture computer, calls [XGTextureAddressComputer::GetResourceLayout method](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcelayout.md), and then releases the texture computer.  
  
If any of the following cases occur, the function returns **E_INVALIDARG**:  
  
  *  If *pDesc* or *pLayout* are null.  
  *  If **XG_TEXTURE1D_DESC.Usage** is XG_USAGE_DYNAMIC. Offline resources are not allowed to have dynamic usage.  
  *  If **XG_TEXTURE1D_DESC.Pitch** is not 0.  
  *  If **XG_TEXTURE1D_DESC.Usage** is XG_USAGE_STAGING and **XG_TEXTURE1D_DESC.TileMode** is not XG_TILE_MODE_LINEAR. Only linear tiling modes are supported with staging resources.  
  *  If the **XG_TEXTURE1D_DESC** flags are not valid.  
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

