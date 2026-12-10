---
author: sdgmiller
title: "GetAbsoluteStreamIndex(size_t MipLevel, ptrdiff_t OffsetFromLevelStart)"
description: "Given a texture's mip level (LOD) and a memory offset from the start of the mip level, lookup the stream index in its associated archive."
kindex: GetAbsoluteStreamIndex(size_t MipLevel, ptrdiff_t OffsetFromLevelStart)
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# GetAbsoluteStreamIndex(size_t MipLevel, ptrdiff_t OffsetFromLevelStart)  

Given a texture's mip level (LOD) and a memory offset from the start of the mip level, lookup the stream index in its associated archive.  

## Syntax  

```cpp
int32_t GetAbsoluteStreamIndex(
  size_t MipLevel,
  ptrdiff_t OffsetFromLevelStart
)
```

### Parameters  

`MipLevel`  
Type: size_t  

The texture's mip level in which to find a stream index.  

`OffsetFromLevelStart`  
Type: ptrdiff_t  

The memory offset from the start of the texture level that is streaming in. This value must be a positive multiple of 64KB (0x10000).  

### Return value

Type: int32_t  

Returns the absolute index of the desired texture stream within its archive. If the request is invalid, returns -1.  

## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTCStreamingTextureReader](./xbtcstreamingtexturereader_getabsolutestreamindex_2.md)  


