---
author: sdgmiller
title: "XG_PLANE_LAYOUT (Xbox Series consoles)"
description: "Describes a mip chain or metadata surface in the hardware layout of a texture."
kindex: XG_PLANE_LAYOUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_PLANE_LAYOUT (Xbox Series consoles)  

Describes a mip chain or metadata surface in the hardware layout of a texture. 

## Syntax  
  
```cpp
typedef struct XG_PLANE_LAYOUT {  
    XG_PLANE_USAGE Usage;  
    UINT64 SizeBytes;  
    UINT64 SliceSizeBytes;  
    UINT64 BaseOffsetBytes;  
    UINT64 BaseAlignmentBytes;  
    UINT32 BytesPerElement;  
    UINT32 StandardMipCount;  
    UINT32 MipTailMipCount;  
    XG_MIPLEVEL_LAYOUT MipLayout[15];  
} XG_PLANE_LAYOUT  
```
  
### Members  
  
*Usage*  
Type: [XG_PLANE_USAGE](../../xg__NR/enums/xg_plane_usage.md)  
  
The plane usage as an [XG_PLANE_USAGE](../../xg__NR/enums/xg_plane_usage.md) enumeration constant. 
  
*SizeBytes*  
Type: UINT64  
  
The size of the entire plane, in bytes. This includes all array slices. 
  
*SliceSizeBytes*  
Type: UINT64  
  
The total size of a single mip chain, which comprises one array slice.
  
*BaseOffsetBytes*  
Type: UINT64  
  
The offset of this plane, in bytes, from the base address of the resource.
  
*BaseAlignmentBytes*  
Type: UINT64  
  
The alignment of the start of this plane, in bytes.
  
*BytesPerElement*  
Type: UINT32  
  
Bytes per element of the texel elements in this plane.
  
*StandardMipCount*  
Type: UINT32  
  
The number of mip levels that are not part of the packed mip tail.
  
*MipTailMipCount*  
Type: UINT32  
  
The number of mip levels that are part of the packed mip tail.

*MipLayout*  
Type: [XG_MIPLEVEL_LAYOUT](./xg_miplevel_layout.md)[15]  
  
The mip-level layout as an array of [XG_MIPLEVEL_LAYOUT](./xg_miplevel_layout.md) structures. 
  
## Remarks  
  
Note that the mip count in XG_RESOURCE_LAYOUT is the sum of the StandardMipCount and MipTailMipCount members of XG_PLANE_LAYOUT.
  
## Requirements  
  
**Header:** xg_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  


