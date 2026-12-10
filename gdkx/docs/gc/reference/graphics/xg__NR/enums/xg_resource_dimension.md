---
author: sdgmiller
title: "XG_RESOURCE_DIMENSION (Xbox One family)"
description: "Identifies the type of a resource."
ms.assetid: T:Windows.Xbox.NativeReference.XG_RESOURCE_DIMENSION
kindex: XG_RESOURCE_DIMENSION
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_RESOURCE_DIMENSION (Xbox One family)  
  
Identifies the type of a resource.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
enum XG_RESOURCE_DIMENSION
{
    XG_RESOURCE_DIMENSION_UNKNOWN = 0,
    XG_RESOURCE_DIMENSION_BUFFER = 1,
    XG_RESOURCE_DIMENSION_TEXTURE1D = 2,
    XG_RESOURCE_DIMENSION_TEXTURE2D = 3,
    XG_RESOURCE_DIMENSION_TEXTURE3D = 4
}  
```
  
<a id="constantsSection"></a>
  
## Constants
  
| Constant| Description|  
| --- | --- |  
| XG_RESOURCE_DIMENSION_UNKNOWN| Resource is of an unknown type. |  
| XG_RESOURCE_DIMENSION_BUFFER| Resource is a buffer. |  
| XG_RESOURCE_DIMENSION_TEXTURE1D| Resource is a 1D texture. |  
| XG_RESOURCE_DIMENSION_TEXTURE2D| Resource is a 2D texture. |  
| XG_RESOURCE_DIMENSION_TEXTURE3D| Resource is a 3D texture. |  
  
<a id="remarksSection"></a>
  
## Remarks
  
This enumeration is used by the [XG_RESOURCE_DESC](../structs/xg_resource_desc.md) and [XG_RESOURCE_LAYOUT](../structs/xg_resource_layout.md) structures to identify the type of a texture resource. `XG_RESOURCE_DIMENSION` is also used by the following functions in the Xbox Graphics (XG) library.  
  
- [XGComputeOptimalTileMode](../functions/xgcomputeoptimaltilemode.md)  
- [XGComputeTileShape](../functions/xgcomputetileshape.md)  
- [XGDecodeDCC](../functions/xgdecodedcc.md)  
- [XGEncodeDCC](../functions/xgencodedcc.md)  
  
For more information about computed texture layouts, see [Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
<a id="seealsoSection"></a>
  
## See also
  
[Native resource management for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/native-resource-management)  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  
  

