---
author: sdgmiller
title: "PrepareTexture"
description: "Prepares the streaming texture reader to calculate stream indices of the specified texture in its archive."
kindex: PrepareTexture
ms.author: jstanard
ms.topic: reference
edited: 05/01/2020
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# PrepareTexture  

Prepares the streaming texture reader to calculate stream indices of the specified texture in its archive.  

## Syntax  

```cpp
HRESULT PrepareTexture(
  const XBTCArchive * pArchive,
  uint32_t ResourceIdx
)
```

### Parameters  

`pArchive`  
Type: const XBTCArchive *  

An open texture archive.  

`ResourceIdx`  
Type: uint32_t  

The index of the resource to be prepared.    

### Return value

Type: HRESULT  

Returns S_OK upon successful preparation. Conditions in which this might fail include: invalid resource index, resource is a data buffer, and texture granularity is "whole mips". Additionally, E_NOTIMPL may be returned for 3D textures, 2D arrays, and non-BC formats.  


## Requirements  

**Header:** XBTC.h  
**Supported Platforms**: Xbox One family consoles and Xbox Series consoles  

## See also  

[XBTC members](../features\graphics\newfeatures\xbtc/xbtc.md)  
[XBTCStreamingTextureReader](./xbtcstreamingtexturereader_getabsolutestreamindex_2.md)  


