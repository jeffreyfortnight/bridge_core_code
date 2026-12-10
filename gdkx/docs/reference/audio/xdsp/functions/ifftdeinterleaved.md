---
author: M-Stahl
title: "IFFTDeinterleaved"
description: "This function applies a 2<sup>N</sup>-sample inverse Fast Fourier Transform. Audio is first interleaved if it is multichannel."
kindex: IFFTDeinterleaved
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IFFTDeinterleaved  

This function applies a 2<sup>N</sup>-sample inverse Fast Fourier Transform (FFT). Audio is interleaved first if it is multichannel.  

## Syntax  
  
```cpp
void DSP::IFFTDeinterleaved(  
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


*pImaginary* &nbsp;&nbsp;\_Inout\_updates\_(((1 << uLog2Length) * uChannelCount) / 4)  
Type: XMVECTOR* __restrict  

  
Imaginary components of the FFT. It must have at least (1 << *uLog2Length* × *uChannelCount*) ÷ 4 elements.  


*pUnityTable* &nbsp;&nbsp;\_In\_reads\_(1 << uLog2Length)  
Type: XMVECTOR* __restrict  

  
Unity table that is used by the FFT. It must have at least (1 << *uLog2Length*) elements. See [FFTInitializeUnityTable](./fftinitializeunitytable.md) for more information.  


*uChannelCount* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Number of channels in the FFT. *uChannelCount* must be greater than zero.  


*uLog2Length* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Base-2 log of the FFT length, in frames. *uLog2Length* must be within [2, 10].  


  
### Return value
Type: void
  
None.  
  
## Remarks
Use the FFIntializeUnityTable function to initialize the *pUnityTable* parameter. The memory for *pReal*, *pImaginary*, and *pUnityTable* parameters must not overlap. *pReal* will be updated with the result of the FFT when the function returns. 

## Requirements  
  
**Header:** xdsp.h
  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)

[FFTInitializeUnityTable](./fftinitializeunitytable.md)

[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)

  
  



