---
author: sdgmiller
title: "XBTC_COMPRESSION_STATS"
description: "Statistics that measure the compression process."
kindex: XBTC_COMPRESSION_STATS
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_COMPRESSION_STATS  

Statistics that measure the compression process.

## Syntax  
  
```cpp
typedef struct XBTC_COMPRESSION_STATS {  
    size_t UncompressedSizeBytes;  
    size_t CompressedSizeBytes;  
    float CompressionTime;  
    float WallTime;  
} XBTC_COMPRESSION_STATS  
```
  
### Members  
  
*UncompressedSizeBytes*  
Type: size_t  
  
Size in bytes of the texture before compression. This includes the padding introduced by tiling.
  
*CompressedSizeBytes*  
Type: size_t  
  
Total size in bytes of all compressed streams.
  
*CompressionTime*  
Type: float  
  
Cumulative time in seconds of compressing across multiple threads. Time is increased for each compression variant attempted.
  
*WallTime*  
Type: float  
  
Actual time in seconds waiting for all compression tasks to complete. Textures with many substreams, e.g. 64KB SFS pages, distribute well over multi-core systems for shorter overall wall time.
  
## Remarks  

*XBTC_COMPRESSION_STATS* is accepted as an optional argument in [XBTCCompressBuffer](../functions/xbtccompressbuffer.md), [XBTCCompressTexture](../functions/xbtccompresstexture.md), and [XBTCTileAndCompressTexture](../functions/xbtctileandcompresstexture.md).

  
## Requirements  
  
**Header:** XBTC.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  


