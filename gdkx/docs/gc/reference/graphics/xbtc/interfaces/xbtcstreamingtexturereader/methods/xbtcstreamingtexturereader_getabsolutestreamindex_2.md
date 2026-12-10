---
author: sdgmiller
title: "GetAbsoluteStreamIndex(size_t MipLevel, uint32_t TileX, uint32_t TileY)"
description: "Given a texture's mip level (LOD) and a tile coordinate, lookup the stream index in its associated archive."
kindex: GetAbsoluteStreamIndex(size_t MipLevel, uint32_t TileX, uint32_t TileY)
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# GetAbsoluteStreamIndex(size_t MipLevel, uint32_t TileX, uint32_t TileY)  

Given a texture's mip level (LOD) and a tile coordinate, lookup the stream index in its associated archive.  

## Syntax  

```cpp

int32_t GetAbsoluteStreamIndex(
  size_t MipLevel,
  uint32_t TileX, 
  uint32_t TileY
)
```

### Parameters  

*MipLevel*  
Type: size_t  

The texture's mip level in which to find a stream index.  

*TileX*  
Type: uint32_t  

Starting from the left side of a mip level, TileX refers to the column index of the desired PRT region. For 128KB and 256KB granularity, there are half as many texture columns as compared to 64KB granularity.  

*TileY*  
Type: uint32_t  

Starting from the top side of a mip level, TileY refers to the row index of the desired PRT region. For 256KB granularity, there are half as many texture rows as compared to 64KB and 128KB granularity.  

### Return value

Type: int32_t  

Returns the absolute index of the desired texture stream within its archive. If the request is invalid, returns -1.  

## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTCStreamingTextureReader](./xbtcstreamingtexturereader_getabsolutestreamindex_2.md)  


