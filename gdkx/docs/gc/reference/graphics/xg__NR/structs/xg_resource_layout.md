---
author: sdgmiller
title: "XG_RESOURCE_LAYOUT (Xbox One family)"
description: "Describes the entire hardware layout of a single resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_RESOURCE_LAYOUT
kindex: XG_RESOURCE_LAYOUT structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_RESOURCE_LAYOUT structure (Xbox One family)  
  
Describes the entire hardware layout of a single resource.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef struct XG_RESOURCE_LAYOUT {  
    UINT64 SizeBytes;
    UINT64 BaseAlignmentBytes;
    UINT32 MipLevels;
    UINT32 Planes;
    XG_PLANE_LAYOUT Plane[4];
    XG_RESOURCE_DIMENSION Dimension;
} XG_RESOURCE_LAYOUT  
```
  
<a id="membersSection"></a>
  
### Members
  
*SizeBytes*  
Type: UINT64  
  
The resource size, in bytes.  
  
*BaseAlignmentBytes*  
Type: UINT64  
  
The base alignment of the resource, in bytes.  
  
*MipLevels*  
Type: UINT32  
  
The maximum number of mipmap levels in the resource.  
  
*Planes*  
Type: UINT32  
  
The maximum number of planes in the resource.  
  
*Plane*  
Type: [XG_PLANE_LAYOUT](./xg_plane_layout_xs.md)\[4\]  
  
The plane layout of the resource, as an array of [XG_PLANE_LAYOUT](./xg_plane_layout_xs.md) structures.  
  
*Dimension*  
Type: [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md)  
  
The dimensionality of the resource, as an [XG_RESOURCE_DIMENSION](../enums/xg_resource_dimension.md) enumeration constant.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure describes the entire hardware layout of a single resource for the Xbox Graphics (XG) library. Certain resource configurations can include up to four (4) planes, with each plane representing a single mip chain.  
  
`XG_RESOURCE_DESC` is used by the following XG library functions & methods:  
  
* [XGComputeBufferLayout](../functions/xgcomputebufferlayout.md)  
* [XGComputeTexture1DLayout](../functions/xgcomputetexture1dlayout.md)  
* [XGComputeTexture2DLayout](../functions/xgcomputetexture2dlayout.md)  
* [XGComputeTexture3DLayout](../functions/xgcomputetexture3dlayout.md)  
* [XGTextureAddressComputer::GetResourceLayout](../interfaces/XGTextureAddressComputer/methods/xgtextureaddresscomputer_getresourcelayout.md)  
  
For more information about the XG library, see [Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


