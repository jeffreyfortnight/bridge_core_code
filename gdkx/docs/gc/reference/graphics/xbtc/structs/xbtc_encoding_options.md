---
author: sdgmiller
title: "XBTC_ENCODING_OPTIONS"
description: "Encoding options for XBTCBlockCompressTexture."
kindex: XBTC_ENCODING_OPTIONS
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_ENCODING_OPTIONS  

Encoding options for [XBTCBlockCompressTexture](../functions/xbtcblockcompresstexture.md).    

## Syntax  
  
```cpp
typedef struct XBTC_ENCODING_OPTIONS {  
    uint32_t PCAPowerIterations : 4;  
    uint32_t RefinementIterations : 4;  
    uint32_t ChannelCountMinusOne : 2;  
    uint32_t BC7ModeMask : 8;  
    uint32_t QualityLevel : 4;  
    uint32_t ContainsColorMap : 1;  
    uint32_t ContainsNormalMap : 1;  
} XBTC_ENCODING_OPTIONS  
```
  
### Members  
  
*PCAPowerIterations*  
Type: uint32_t  
  
Controls the number of iterations used to solve the Principal Component Analysis problem. This requires iterative matrix multiplication and renormalization to approximate the eigenmatrix/vector pair.
  
*RefinementIterations*  
Type: uint32_t  
  
Controls the number of endpoint refinement iterations. When searching for endpoints in a 3D point cloud, simulated annealing or other process may evaluate whether better endpoints may be found.
  
*ChannelCountMinusOne*  
Type: uint32_t  
  
Specify how many texture channels contain important information. This is particularly important for BC7 encoding which has both RGB and RGBA modes.
  
*BC7ModeMask*  
Type: uint32_t  
  
An optional mask for restricting BC7 encoding behavior. By restricting to one or two modes, a texture is generally more compressible but quality is reduced. Strategies will be introduced later to balance compression and quality automatically.
  
*QualityLevel*  
Type: uint32_t  
  
Reserved but not implemented. Controls the quality vs. compressibility trade-off. The default of 15 represents maximum quality with minimal compression. A quality of 0 will compress the best using BCPack but will suffer in quality.
  
*ContainsColorMap*  
Type: uint32_t  
  
Reserved but not implemented. Guide the encoder to reduce RGB error.
  
*ContainsNormalMap*  
Type: uint32_t  
  
Reserved but not implemented. Guide the encoder to reduce normal map error assuming texture samples will be normalized.
  
  
## Requirements  
  
**Header:** XBTC.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  


