---
author: sdgmiller
title: "XBTC_STREAM_GRANULARITY"
description: "Texture streaming options."
kindex: XBTC_STREAM_GRANULARITY
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_STREAM_GRANULARITY  

Stream granularity refers to size of texture regions compressed separately for streaming. The default is to compress whole mip levels independently. When PRT or SFS is employed, texture streams must be a multiple of the 64KB virtual memory page size. They also require a 64KB tiling mode.

## Syntax  

```cpp
enum XBTC_STREAM_GRANULARITY
{
  XBTC_STREAM_GRANULARITY_WHOLE_MIPS = 0x0,
  XBTC_STREAM_GRANULARITY_64KB = 0x1,
  XBTC_STREAM_GRANULARITY_128KB = 0x2,
  XBTC_STREAM_GRANULARITY_256KB = 0x3
}
```

## Constants  

| Constant | Description |
| -------- | ----------- |
| XBTC_STREAM_GRANULARITY_WHOLE_MIPS | Compress whole mips for streaming. |  
| XBTC_STREAM_GRANULARITY_64KB | Compress individual pages for streaming (requires 64KB tiling). |  
| XBTC_STREAM_GRANULARITY_128KB | Compress 2x1 (contiguous) pages for streaming (requires 64KB tiling). |  
| XBTC_STREAM_GRANULARITY_256KB | Compress 2x2 page clusters for streaming (requires 64KB tiling). |  

## Remarks  

*XBTC_STREAM_GRANULARITY* is used in the [XBTC_TEXTURE_INFO](../structs/xbtc_texture_info.md) structure.

XBTC_STREAM_GRANULARITY_64KB is equivalent to the deprecated tiling mode XBTC_TILING_SCARLETT_64KB_PRT.

*CAUTION:* XBTC_STREAM_GRANULARITY_256KB assumes a square 2x2 arrangement of VM pages. Because pages appear in a linear (typewriter) order, the two halves may be discontiguous in VM address space. To avoid a secondary copy, use DirectStorage's ability to write to an array of VM page IDs.

The following functions use this enumeration:

* [XBTCCompressTexture](../functions/xbtccompresstexture.md)
* [XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md)

## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTC overview](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/newfeatures/xbtc/xbtc)  


