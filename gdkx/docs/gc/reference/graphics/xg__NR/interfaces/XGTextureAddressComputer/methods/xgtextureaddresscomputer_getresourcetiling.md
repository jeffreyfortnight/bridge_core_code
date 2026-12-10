---
author: sdgmiller
title: "XGTextureAddressComputer::GetResourceTiling (Xbox One family)"
description: "Returns the resource tiling layout if the resource is created as a tiled resource by using the XG_RESOURCE_MISC_TILED flag."
ms.assetid: M:Windows.Xbox.NativeReference.XGTextureAddressComputer.GetResourceTiling(UINT32@,XG_PACKED_MIP_DESC@,XG_TILE_SHAPE@,UINT32@,UINT32,XG_SUBRESOURCE_TILING@)
kindex:
- GetResourceTiling method
- XGTextureAddressComputer--GetResourceTiling method
ms.author: mattlee
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTextureAddressComputer::GetResourceTiling (Xbox One family)  
  
Returns the resource tiling layout if the resource is created as a tiled resource by using the XG_RESOURCE_MISC_TILED flag.  
  
<a id="syntaxSection"></a>
  
## Syntax  

```cpp
HRESULT GetResourceTiling(
         UINT32 *pNumTilesForEntireResource,
         XG_PACKED_MIP_DESC *pPackedMipDesc,
         XG_TILE_SHAPE *pStandardTileShapeForNonPackedMips,
         UINT32 *pNumSubresourceTilings,
         UINT32 FirstSubresourceTilingToGet,
         XG_SUBRESOURCE_TILING *pSubresourceTilingsForNonPackedMips
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*pNumTilesForEntireResource* &nbsp;&nbsp;\_Out\_opt\_  
Type: UINT32 *  

The number of tiles for the entire resource, as a pointer to UINT32.  
  
*pPackedMipDesc* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XG_PACKED_MIP_DESC*](../../../structs/xg_packed_mip_desc.md)  

The description of the packed mip, as a pointer to an [XG_PACKED_MIP_DESC](../../../structs/xg_packed_mip_desc.md) structure.  
  
*pStandardTileShapeForNonPackedMips* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XG_TILE_SHAPE*](../../../structs/xg_tile_shape.md)  

The standard tile shape for non-packed mips, as a pointer to an [XG_TILE_SHAPE](../../../structs/xg_tile_shape.md) structure.  
  
*pNumSubresourceTilings* &nbsp;&nbsp;\_Inout\_opt\_  
Type: UINT32 *  

The number of subresource tilings, as a pointer to UINT32.  
  
*FirstSubresourceTilingToGet* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The first subresource tiling to get, as a UINT32.  
  
*pSubresourceTilingsForNonPackedMips* &nbsp;&nbsp;\_Out\_writes\_(*pNumSubresourceTilings)  
Type: [XG_SUBRESOURCE_TILING*](../../../structs/xg_subresource_tiling.md)  

The subresource tilings for non-packed mips, as a pointer to an [XG_SUBRESOURCE_TILING](../../../structs/xg_subresource_tiling.md) structure.  
  
<a id="ID4EP"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
This method returns the resource tiling layout if the resource is created as a tiled resource by using the [XG_RESOURCE_MISC_TILED](../../../enums/xg_resource_misc_flag.md) flag.  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="ID4EWC"></a>
  
## See also  
[XGTextureAddressComputer](./xgtextureaddresscomputer_copyfromsubresource.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


