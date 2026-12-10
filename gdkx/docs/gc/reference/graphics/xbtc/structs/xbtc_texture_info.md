---
author: sdgmiller
title: "XBTC_TEXTURE_INFO"
description: "Information about a texture in an archive."
kindex: XBTC_TEXTURE_INFO
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_TEXTURE_INFO
  
Information about a texture in an archive.  
  
<a id="syntaxSection"></a>
  
## Syntax  
  
```cpp
typedef struct XBTC_TEXTURE_INFO {  
    uint64_t Format : 8;  
    uint64_t Dimension : 2;  
    uint64_t Width : 14;  
    uint64_t Height : 14;  
    uint64_t Depth : 11;  
    uint64_t TileMode : 3;  
    uint64_t MipCount : 4;  
    uint64_t MipStreams : 4;  
    uint64_t Granularity : 2;  
    uint64_t Reserved : 2;  
} XBTC_TEXTURE_INFO  
```
  
<a id="membersSection"></a>
  
### Members
  
*Format*  
Type: uint64_t  
  
The format of the texture, as a [DXGI_FORMAT](https://learn.microsoft.com/windows/win32/api/dxgiformat/ne-dxgiformat-dxgi_format) enumeration value.  
  
*Dimension*  
Type: uint64_t  
  
The dimension of the texture, as an [XBTC_TEX_DIMENSION](../enums/xbtc_tex_dimension.md) enumeration value.  
  
*Width*  
Type: uint64_t  
  
The width in pixels, minus 1, of mip 0.  
  
*Height*  
Type: uint64_t  
  
The height in pixels, minus 1, of mip 0.  
  
*Depth*  
Type: uint64_t  
  
The depth (or array count), minus 1.  
  
*TileMode*  
Type: uint64_t  
  
The tiling mode of the texture, as an [XBTC_TILING_MODE](../enums/xbtc_tiling_mode.md) enumeration value.   
  
*MipCount*  
Type: uint64_t  
  
The total number of Level of Detail (LOD) mipmaps.  
  
*MipStreams*  
Type: uint64_t  
  
The number of additional LODs that can be streamed after initial load.  

*Granularity*  
Type: uint64_t  

One of [XBTC_STREAM_GRANULARITY](../enums/xbtc_stream_granularity.md).
  
*Reserved*  
Type: uint64_t  
  
Reserved for internal use.  
  
<a id="remarksSection"></a>
  
## Remarks
  
Use the [GetTextureInfo](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_gettextureinfo.md) method of an [XBTCArchiveReader](../interfaces/XBTCArchiveReader/xbtcarchivereader.md) instance to access this structure for a specified texture in an archive.  
  
Use this structure to get information about a texture, such as the format, dimension, and number of LODs included in the texture. You can use the [GetTextureOffset](../interfaces/XBTCArchiveReader/methods/xbtcarchivereader_gettextureoffset.md) method to determine which compressed streams map to a texture, and to get the starting offset in the archive for the stream data of that texture. For more information about the contents and structure of an XBTC archive, see [Xbox Texture Compressor (XBTC) archive file specification](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc-archive-format).  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** XBTC.h  
  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[XBTC_ARCHIVE_HEADER](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC_OFFSET_AND_INDEX](../gc/index.md)  
[XBTC_STREAM_INFO](./xbtc_stream_info.md)  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  
  


