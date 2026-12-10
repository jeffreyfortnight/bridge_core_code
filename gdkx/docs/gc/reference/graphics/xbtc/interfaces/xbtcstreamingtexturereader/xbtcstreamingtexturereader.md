---
author: sdgmiller
title: "XBTCStreamingTextureReader (Interface contents)"
description: "Helper class for looking up stream indices associated with PRT texture regions"
kindex: XBTCStreamingTextureReader
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCStreamingTextureReader  

Helper class for looking up stream indices associated with PRT texture regions  

## Syntax  

```cpp
class XBTCStreamingTextureReader
```

  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetAbsoluteStreamIndex(size_t MipLevel, uint32_t TileX, uint32_t TileY)](./methods/xbtcstreamingtexturereader_getabsolutestreamindex_2.md) | Given a texture's mip level (LOD) and a tile coordinate, lookup the stream index in its associated archive. |  
| [GetAbsoluteStreamIndex(size_t MipLevel, ptrdiff_t OffsetFromLevelStart)](./methods/xbtcstreamingtexturereader_getabsolutestreamindex.md) | Given a texture's mip level (LOD) and a memory offset from the start of the mip level, lookup the stream index in its associated archive. |  
| [PrepareTexture](./methods/xbtcstreamingtexturereader_preparetexture.md) | Prepares the streaming texture reader to calculate stream indices of the specified texture in its archive. |  
| [XBTCStreamingTextureReader](./methods/xbtcstreamingtexturereader_xbtcstreamingtexturereader.md) | Creates an instance of XBTCStreamingTextureReader. |  
  

## Remarks  

*XBTCStreamingTextureReader* is for use in conjunction with [XBTCArchiveReader](../XBTCArchiveReader/xbtcarchivereader.md) to stream compressed regions of granularity 64KB, 128KB, or 256KB.  

## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  


