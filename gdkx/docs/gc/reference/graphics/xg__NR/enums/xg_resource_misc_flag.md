---
author: sdgmiller
title: "XG_RESOURCE_MISC_FLAG (Xbox One family)"
description: "Identifies options for resources."
ms.assetid: T:Windows.Xbox.NativeReference.XG_RESOURCE_MISC_FLAG
kindex: XG_RESOURCE_MISC_FLAG
ms.author: mattlee
ms.topic: reference
edited: 06/29/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_RESOURCE_MISC_FLAG (Xbox One family)  
  
Identifies options for resources.
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
enum XG_RESOURCE_MISC_FLAG
{
    XG_RESOURCE_MISC_GENERATE_MIPS = 0x1L,
    XG_RESOURCE_MISC_TEXTURECUBE = 0x4L,
    XG_RESOURCE_MISC_DRAWINDIRECT_ARGS = 0x10L,
    XG_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20L,
    XG_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40L,
    XG_RESOURCE_MISC_RESOURCE_CLAMP = 0x80L,
    XG_RESOURCE_MISC_RESTRICTED_CONTENT = 0x1000L,
    XG_RESOURCE_MISC_ESRAM_RESIDENT = 0x20000L,
    XG_RESOURCE_MISC_NO_COLOR_COMPRESSION = 0x80000L,
    XG_RESOURCE_MISC_NO_DEPTH_COMPRESSION = 0x100000L,
    XG_RESOURCE_MISC_NO_STENCIL_COMPRESSION = 0x200000L,
    XG_RESOURCE_MISC_ALLOW_DCC = 0x400000L,
    XG_RESOURCE_MISC_FORCE_TEXTURE_COMPATIBILITY = 0x8000L,
    XG_RESOURCE_MISC_TILE_POOL = 0x4000000L,
    XG_RESOURCE_MISC_TILED = 0x8000000L,  
}  
```
  
<a id="ID4EDF"></a>
  
## Constants  
  
| Constant | Description | 
| -------- | ----------- | 
| XG_RESOURCE_MISC_GENERATE_MIPS | Enables MIP map generation. The resource must be created with the [bind flags](./xg_bind_flag.md) that specify that the resource is a render target and a shader resource. |
| XG_RESOURCE_MISC_TEXTURECUBE | Sets a resource to be a cube texture created from a [Texture2DArray](https://msdn.microsoft.com/library/ff471526.aspx) that contains six textures. |
| XG_RESOURCE_MISC_DRAWINDIRECT_ARGS | Enables instancing of GPU-generated content. |
| XG_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS | Enables a resource as a [byte address buffer](https://msdn.microsoft.com/library/ff476335.aspx). |
| XG_RESOURCE_MISC_BUFFER_STRUCTURED | Enables a resource as a [structured buffer](https://msdn.microsoft.com/library/ff476335.aspx). |
| XG_RESOURCE_MISC_RESOURCE_CLAMP | Enables a resource with MIP map clamping. |
| XG_RESOURCE_MISC_RESTRICTED_CONTENT | Set this flag to indicate that the resource might contain protected content and, therefore, the operating system is to use the resource only when the driver and hardware support content protection. If they don't, then an attempt to create a resource by using this flag will fail. |
| XG_RESOURCE_MISC_ESRAM_RESIDENT | Set this flag when you want ESRAM to be used for your resource (buffer or texture). This will allow your resource to be used in the fastest possible memory. |
| XG_RESOURCE_MISC_NO_COLOR_COMPRESSION | Disables color compression. |
| XG_RESOURCE_MISC_NO_DEPTH_COMPRESSION | Disables depth compression. |
| XG_RESOURCE_MISC_NO_STENCIL_COMPRESSION | Disables stencil compression. |
| XG_RESOURCE_MISC_ALLOW_DCC | Allows Delta Color Compression (DCC). |
| XG_RESOURCE_MISC_FORCE_TEXTURE_COMPATIBILITY | Forces delta color&ndash;compressed resources to maintain compatibility with texture sampling. |
| XG_RESOURCE_MISC_TILE_POOL | Set this flag to indicate that the resource is a tile pool. |
| XG_RESOURCE_MISC_TILED | Set this flag to indicate that the resource is a tiled resource. |
  
<a id="remarks"></a>
  
## Remarks  
  
This enumeration is used in the MiscFlags member of the [XG_BUFFER_DESC](../structs/xg_buffer_desc.md), [XG_TEXTURE1D_DESC](../structs/xg_texture1d_desc.md), [XG_TEXTURE2D_DESC](../structs/xg_texture2d_desc.md), and [XG_TEXTURE3D_DESC](../structs/xg_texture3d_desc.md) structures.  
  
These flags can be combined by bitwise OR.  

<a id="requirements"></a>
  
## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[XG reference](../gc\reference\graphics\xg__NR/xg_members.md)  


