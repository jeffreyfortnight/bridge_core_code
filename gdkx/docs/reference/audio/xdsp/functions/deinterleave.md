---
author: M-Stahl
title: "Deinterleave"
description: "This function deinterleaves audio samples such that all samples corresponding to a specified channel are contiguous."
kindex: Deinterleave
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Deinterleave  

This function deinterleaves audio samples such that all samples corresponding to a specified channel are contiguous.  

## Syntax  
  
```cpp
void DSP::Deinterleave(  
         XMVECTOR* __restrict pOutput,  
         const XMVECTOR* __restrict pInput,  
         const size_t uChannelCount,  
         const size_t uFrameCount  
)  
```  
  
### Parameters  
  
*pOutput* &nbsp;&nbsp;\_Out\_writes\_((uChannelCount * uFrameCount) / 4)  
Type: XMVECTOR* __restrict  

  
Caller-provided array of XMVECTOR elements that receives the samples in deinterleaved form. It cannot overlap pInput, and it must have at least (*uChannelCount* × *uFrameCount*) ÷ 4 elements.  


*pInput* &nbsp;&nbsp;\_In\_reads\_((uChannelCount * uFrameCount) / 4)  
Type: XMVECTOR* __restrict  

  
Caller-provided array of XMVECTOR elements that supplies audio samples in interleaved form. It cannot overlap pOutput, and it must have at least (*uChannelCount* × *uFrameCount*) ÷ 4 elements.  


*uChannelCount* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Number of channels contained in the data. *uChannelCount* must be greater than 1.  


*uFrameCount* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Number of frames of valid data. *uFrameCount* must be greater than 0.  


  
### Return value
Type: void
  
None.  
  
## Remarks  
  
As an example, audio of the form [LRLRLR] becomes [LLLRRR]. For more information about deinterleave audio channels, see [De-interleave audio channels using SIMD instructions](https://stackoverflow.com/questions/39196188/de-interleave-audio-channels-using-simd-instructions). For more information about the interleave function, see [Interleave](./deinterleave.md).  
  
## Requirements  
  
**Header:** xdsp.h
  

  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)
  
[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)

[FFTInterleaved](./fftinterleaved.md)
  
  



