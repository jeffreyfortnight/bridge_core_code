---
author: M-Stahl
title: "FFTInitializeUnityTable"
description: "Initializes unity roots lookup table used by Fast Fourier Transform functions."
kindex: FFTInitializeUnityTable
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# FFTInitializeUnityTable  

Initializes a unity roots lookup table used by Fast Fourier Transform functions.  

## Syntax  
  
```cpp
void DSP::FFTInitializeUnityTable(  
         XMVECTOR* __restrict pUnityTable,  
         size_t uLength  
)  
```  
  
### Parameters  
  
*pUnityTable* &nbsp;&nbsp;\_Out\_writes\_(uLength)  
Type: XMVECTOR* __restrict  

  
Caller-provided array of XMVECTOR elements that will be populated with the unity table values. The array passed to *pUnityTable* must be at least *uLength* elements long.  


*uLength* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
FFT length in frames (sample count / channel count). *uLength* must be a power of two and greater than 16.  


  
### Return value
Type: void
  
None.  
  
## Remarks  
  
Once it is initialized, the table does not need to be initialized again unless you require a different FFT length.  
  
Unity tables for FFT lengths of 16 and below are hard-coded into the respective FFT functions: [FFT16](./fft16.md), [FFT8](./fft8.md), and [FFT4](./fft4.md). They do not need to be initialized.  
  
All buffer parameters must be 16-byte aligned. Audio data must be FLOAT32 mono.  
  
  
## Requirements  
  
**Header:** xdsp.h
  

  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)

[FFTInterleaved](./fftinterleaved.md)
  
  



