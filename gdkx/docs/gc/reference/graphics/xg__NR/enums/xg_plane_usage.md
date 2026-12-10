---
author: sdgmiller
title: "XG_PLANE_USAGE (Xbox One family)"
description: "Represents the intended usage of a plane in a texture resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_PLANE_USAGE
kindex: XG_PLANE_USAGE
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_PLANE_USAGE (Xbox One family)  
  
Represents the intended usage of a plane in a texture resource.
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
enum XG_PLANE_USAGE
{
    XG_PLANE_USAGE_UNUSED = 0,
    XG_PLANE_USAGE_DEFAULT = 1,
    XG_PLANE_USAGE_COLOR_MASK = 2,
    XG_PLANE_USAGE_FRAGMENT_MASK = 3,
    XG_PLANE_USAGE_HTILE = 4,
    XG_PLANE_USAGE_LUMA = 5,
    XG_PLANE_USAGE_CHROMA = 6,
    XG_PLANE_USAGE_DEPTH = 7,
    XG_PLANE_USAGE_STENCIL = 8,
    XG_PLANE_USAGE_DELTA_COLOR_COMPRESSION = 9,  
}  
```
  
<a id="constantsSection"></a>
  
## Constants
  
| Constant | Description |  
| --- | --- |  
| XG_PLANE_USAGE_UNUSED | The plane is unused by the texture layout. |  
| XG_PLANE_USAGE_DEFAULT | The default plane. |  
| XG_PLANE_USAGE_COLOR_MASK | The CMask, or color mask, plane. |  
| XG_PLANE_USAGE_FRAGMENT_MASK | The FMask, or fragment mask, plane. |  
| XG_PLANE_USAGE_HTILE | The HTile plane. |  
| XG_PLANE_USAGE_LUMA | The luma, or luminance, plane. |  
| XG_PLANE_USAGE_CHROMA | The chroma, or chrominance, plane. |  
| XG_PLANE_USAGE_DEPTH | The depth plane. |  
| XG_PLANE_USAGE_STENCIL | The stencil plane. |  
| XG_PLANE_USAGE_DELTA_COLOR_COMPRESSION | The Delta Color Compression (DCC) plane. |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used by the [XG_PLANE_LAYOUT](../structs/xg_plane_layout.md) structure to identify the usage of a mip chain or plane in a computed texture layout represented by an [XG_RESOURCE_LAYOUT](../structs/xg_resource_layout.md) structure. Each computed texture layout contains between 1 and 4 planes, each represented by an `XG_PLANE_LAYOUT` structure. In turn, a plane contains between 1 and 16 mip levels, each represented by an [XG_MIPLEVEL_LAYOUT](../structs/xg_miplevel_layout.md) structure. The `XG_RESOURCE_LAYOUT` structure is used by several Xbox Graphics (XG) library objects and functions to compute addresses, hardware layouts, and alignments for textures.  
  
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
  

