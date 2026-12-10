---
author: M-Stahl
title: "FFTInterleaved"
description: "Applies a 2<sup>N</sup>-sample Fast Fourier Transform (FFT), and it unswizzles the result such that the samples are arranged by increasing frequency. Audio is first deinterleaved if it is multichannel."
kindex: FFTInterleaved
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# FFTInterleaved  

Applies a 2<sup>N</sup>-sample Fast Fourier Transform (FFT), and it unswizzles the result so that the samples are arranged by increasing frequency. Audio is first deinterleaved if it is multichannel.  

## Syntax  
  
```cpp
void DSP::FFTInterleaved(  
         XMVECTOR* __restrict pReal,  
         XMVECTOR* __restrict pImaginary,  
         const XMVECTOR* __restrict pUnityTable,  
         const size_t uChannelCount,  
         const size_t uLog2Length  
)  
```  
  
### Parameters  
  
*pReal* &nbsp;&nbsp;\_Inout\_updates\_(((1 << uLog2Length) * uChannelCount) / 4)  
Type: XMVECTOR* __restrict  

  
Real components of the FFT. It must have at least (1 << *uLog2Length* × *uChannelCount*) ÷ 4 elements.  


*pImaginary* &nbsp;&nbsp;\_Out\_writes\_(((1 << uLog2Length) * uChannelCount) / 4)  
Type: XMVECTOR* __restrict  

  
Imaginary components of the FFT. It must have at least (1 << *uLog2Length* × *uChannelCount*) ÷ 4 elements.  


*pUnityTable* &nbsp;&nbsp;\_In\_reads\_(1 << uLog2Length)  
Type: XMVECTOR* __restrict  

  
Unity table to be used by the FFT. It must have at least (1 << *uLog2Length*) elements.  


*uChannelCount* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Number of channels in the FFT. *uChannelCount* must be within [1, 6].  


*uLog2Length* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Base-2 log of the FFT length in frames. *uLog2Length* must be within [2, 9].  


  
### Return value
Type: void
  
None.  
  
  
## Remarks
The memory pointed to by the parameters pReal, pImaginary, and pUnityTable must not overlap. Use the FFTIntializeUnityTable function to assign a value to the pUnityTable parameter. The FFTInitializedUnityTable function initializes a unity roots lookup table used by FFT functions.  

## Requirements  
**Header:** xdsp.h
  

  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)

[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)

[Deinterleave](./deinterleave.md)

[FFTInitializeUnityTable](./fftinitializeunitytable.md)

[FFTUnswizzle](./fftunswizzle.md)
  
  



