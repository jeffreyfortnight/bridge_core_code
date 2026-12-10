---
author: sdgmiller
title: "XG_PLANE_LAYOUT (Xbox One family)"
description: "Describes a mip chain in the hardware layout of a texture."
ms.assetid: T:Windows.Xbox.NativeReference.XG_PLANE_LAYOUT
kindex: XG_PLANE_LAYOUT structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_PLANE_LAYOUT structure (Xbox One family)  
  
Describes a mip chain in the hardware layout of a texture.  
  
<a id="syntaxSection"></a>
  
## Syntax  
```cpp
typedef struct XG_PLANE_LAYOUT {  
    XG_PLANE_USAGE Usage;
    UINT64 SizeBytes;
    UINT64 BaseOffsetBytes;
    UINT64 BaseAlignmentBytes;
    UINT32 BytesPerElement;
    XG_MIPLEVEL_LAYOUT MipLayout[15];
} XG_PLANE_LAYOUT  
```
  
<a id="membersSection"></a>
  
### Members
  
*Usage*  
Type: [XG_PLANE_USAGE](../enums/xg_plane_usage.md)  
  
The intended usage of the mip chain.  
  
*SizeBytes*  
Type: UINT64  

The size, in bytes, of the mip chain.  
  
*BaseOffsetBytes*  
Type: UINT64  
  
The base offset, in bytes, of the mip chain.  
  
*BaseAlignmentBytes*  
Type: UINT64  
  
The base alignment, in bytes, of the mip chain.  
  
*BytesPerElement*  
Type: UINT32  
  
The number of bytes per element in the mip chain.  
  
*MipLayout*  
Type: [XG_MIPLEVEL_LAYOUT](./xg_miplevel_layout.md)[15]  
  
The layouts for the mip levels in the mip chain.  
  
<a id="remarks"></a>
  
## Remarks  
  
This structure describes a mip chain or plane in a computed texture layout represented by an [XG_RESOURCE_LAYOUT](./xg_resource_layout.md) structure. Each computed texture layout contains between 1 and 4 planes, each represented by an `XG_PLANE_LAYOUT` structure. In turn, a plane contains between 1 and 16 mip levels, each represented by an [XG_MIPLEVEL_LAYOUT](./xg_miplevel_layout.md) structure. The `XG_RESOURCE_LAYOUT` structure is used by several Xbox Graphics (XG) library objects and functions to compute addresses, hardware layouts, and alignments for textures.  
  
For more information about computed texture layouts, see [Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts).  
  
<a id="requirementsSection"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XGComputeBankRotationAddress](../functions/xgcomputebankrotationaddress.md)  
[XGComputeBufferLayout](../functions/xgcomputebufferlayout.md)  
[XGTextureAddressComputer](../interfaces/XGTextureAddressComputer/xgtextureaddresscomputer.md)  
[XGComputeTexture1DLayout](../functions/xgcomputetexture1dlayout.md)  
[XGComputeTexture2DLayout](../functions/xgcomputetexture2dlayout.md)  
[XGComputeTexture3DLayout](../functions/xgcomputetexture3dlayout.md)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  


