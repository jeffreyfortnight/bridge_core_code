---
author: sdgmiller
title: "XBTCArchive::GetBaseTextureSize"
description: "Returns the uncompressed size of the first stream associated with a texture."
kindex:
- GetBaseTextureSize
- XBTCArchive::GetBaseTextureSize
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTCArchive::GetBaseTextureSize  

Returns the uncompressed size of the first stream associated with a texture.  

## Syntax  

```cpp
int32_t GetBaseTextureSize(
  uint32_t ResourceIdx
)
```

### Parameters  

`ResourceIdx`  
Type: uint32_t  

The zero-based index of the texture.  

### Return value
  
Type: int32_t  

The uncompressed size of the first stream associated with the texture.

## Remarks  

*GetBaseTextureSize* is for use with streamable textures.  

## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTCArchive](./xbtcarchivereader_xbtcarchivereader.md)  


