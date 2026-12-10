---
author: sdgmiller
title: "XGComputeTileShape (Xbox One family)"
description: "Returns the shape of a single-tiled resource tile for the specified format."
ms.assetid: M:Windows.Xbox.NativeReference.XGComputeTileShape(XG_RESOURCE_DIMENSION,XG_FORMAT,UINT32,UINT32,XG_TILE_SHAPE@,XG_TILE_SHAPE_ELEMENTS@)
kindex: XGComputeTileShape
ms.author: mattlee
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGComputeTileShape (Xbox One family)  
  
Returns the shape of a single-tiled resource tile for the specified format.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
HRESULT XGComputeTileShape(
         XG_RESOURCE_DIMENSION Dimension,
         XG_FORMAT Format,
         UINT32 BytesPerElement,
         UINT32 SampleCount,
         XG_TILE_SHAPE *pTileShapeInTexels,
         XG_TILE_SHAPE_ELEMENTS *pTileShapeInElements
)  
```
  
<a id="ID4EG"></a>
  
### Parameters  
  
*Dimension* &nbsp;&nbsp;\_In\_  
Type: [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md)  

The resource's dimension as an [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md) enumeration constant, such as for unknown, buffer, 1D texture, 2D texture, or 3D texture.  


  
*Format* &nbsp;&nbsp;\_In\_  
Type: [XG_FORMAT](../enums/xg_format.md)  

The format as an [XG_FORMAT](../enums/xg_format.md) enumeration constant, such as XG_FORMAT_R32G32B32_UINT.  
  * If *Format* is XG_FORMAT_UNKNOWN, then the *BytesPerElement* parameter is used instead and *BytesPerElement* must be 1, 2, 4, 8, or 16 bytes.  
  * If *Format* is not XG_FORMAT_UNKNOWN, then the value of *BytesPerElement* is ignored and is computed by this function.  
  
*BytesPerElement* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The bytes per element, as a UINT32.  
  
*SampleCount* &nbsp;&nbsp;\_In\_  
Type: UINT32  

For all resource dimensions other than Texture2D, *SampleCount* must be 1. For Texture2D, *SampleCount* must be 1, 2, 4, or 8.  
  
*pTileShapeInTexels* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XG_TILE_SHAPE*](../structs/xg_tile_shape.md)  

The tile shape, in textels, as a pointer to an [XG_TILE_SHAPE](../structs/xg_tile_shape.md) structure. If *Format* is XG_FORMAT_UNKNOWN, then *pTileShapeInTexels* will be filled with zeros if present.  
  
*pTileShapeInElements* &nbsp;&nbsp;\_Out\_opt\_  
Type: [XG_TILE_SHAPE_ELEMENTS*](../structs/xg_tile_shape_elements.md)  

The tile shape, in elements, as a pointer to an [XG_TILE_SHAPE_ELEMENTS](../structs/xg_tile_shape_elements.md) structure.  
  
<a id="ID4EO"></a>
  
### Return value  
Type: [HRESULT](https://learn.microsoft.com/openspecs/windows_protocols/ms-erref/0642cb2f-2075-4469-918c-4441e69c548a)  
  
Returns **S_OK** if successful; otherwise, returns an error code. For a list of error codes, see [Error Codes](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/errorcodes).  
  
<a id="remarks"></a>
  
## Remarks  
  
This function returns the shape of a single-tiled resource tile for the specified format. The tile shape is returned in the units of texels as well as elements.   
  
<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  

