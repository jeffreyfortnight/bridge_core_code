---
author: M-Stahl
title: "FFT4"
description: "Fast Fourier Transform with four samples."
kindex: FFT4
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# FFT4  

Fast Fourier Transform with four samples.  

## Syntax  
  
```cpp
void FFT4(  
         XMVECTOR* __restrict pReal,  
         XMVECTOR* __restrict pImaginary,  
         const size_t uCount= 1  
)  
```  
  
### Parameters  
  
*pReal* &nbsp;&nbsp;\_Inout\_updates\_(uCount)  
Type: XMVECTOR* __restrict  

  
Real components of the FFT. Must have at least *uCount* elements.  
  

*pImaginary* &nbsp;&nbsp;\_Inout\_updates\_(uCount)  
Type: XMVECTOR* __restrict  

  
Imaginary components of the FFT. Must have at least *uCount* elements.  

  
*uCount* &nbsp;&nbsp;\_In\_  
Type: size_t  
  
Number of FFT iterations.  
  

  
### Return value
Type: void
  
None.  
  
## Remarks  
  
For FFTs with a number of samples that are less than or equal to 16, use [FFT16](./fft16.md), [FFT8](./fft8.md), or [FFT4](./fft4.md).

All buffer parameters must be 16-byte aligned. Audio data must be FLOAT32 mono.  
  
## Requirements  
  
**Header:** xdsp.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)
  
  



