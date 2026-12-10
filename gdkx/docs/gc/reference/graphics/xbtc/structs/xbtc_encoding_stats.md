---
author: sdgmiller
title: "XBTC_ENCODING_STATS"
description: "Statistics that measure the BCn encoding process."
kindex: XBTC_ENCODING_STATS
ms.author: jstanard
ms.topic: reference
edited: 00/00/0000
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# XBTC_ENCODING_STATS  

Statistics that measure the BCn encoding process.

## Syntax  
  
```cpp
typedef struct XBTC_ENCODING_STATS {
    uint64_t NumSamples;
    uint32_t CRC32;
    float ErrorRange;
    float RMSE[4];
    float PSNR[4];
    float MaxError[4];
    float MaxNormError[4]; 
    float EncodingTimeMS;  
} XBTC_ENCODING_STATS  
```
  
### Members  

*NumSamples*  
Type: uint64_t  
  
Total number of texels sampled to compute the mean.
  
*CRC32*  
Type: uint32_t  
  
A hash of the encoded texture to test for determinism across GPU vendors.

*ErrorRange*  
Type: float

The maximum theoretical error per channel; the range of the signal. For example, an 8-bit signal would have a range of '255'.

*RMSE*  
Type: float[4]  
  
Square root of the mean squared error summation, measured per channel.  Errors are normalized over the range such that they should be multiplied by ErrorRange to get a canonical value.
  
*PSNR*  
Type: float[4]  
  
Peak signal to noise ratio (dB), measured per channel.
  
*MaxError*  
Type: float[4]  
  
The maximum error observed across all samples, measured per channel.

*MaxNormError*  
Type: float[4]  
  
The maximum error observed across all samples, measured as the norm (length) of the error vector. The four elements of the array are the 1D - 4D error vector lengths.  For example, the maximum per-pixel error of a 3-channel texture would be in MaxNormError[2].

*EncodingTimeMS*  
Type: float  
  
The GPU encoding time in milliseconds.
  
  
## Remarks  

*XBTC_ENCODING_STATS* is accepted as an optional argument in [XBTCBlockCompressTexture](../functions/xbtcblockcompresstexture.md).
  
## Requirements  
  
**Header:** XBTC.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[XBTC](../features\graphics\newfeatures\xbtc/xbtc.md)  


