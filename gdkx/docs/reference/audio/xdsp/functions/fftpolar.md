---
author: M-Stahl
title: "FFTPolar"
description: "Converts complex components into their polar form."
kindex: FFTPolar
ms.topic: reference
edited: 07/15/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# FFTPolar  

Converts complex components into their polar form.  

## Syntax  
  
```cpp
void DSP::FFTPolar(  
         XMVECTOR* __restrict pOutput,  
         const XMVECTOR* __restrict pInputReal,  
         const XMVECTOR* __restrict pInputImaginary,  
         const size_t uLength  
)  
```  
  
### Parameters  
  
*pOutput* &nbsp;&nbsp;\_Out\_writes\_(uLength / 4)  
Type: XMVECTOR* __restrict  

  
Caller-supplied output buffer that receives samples in polar form. *pOutput* must have at least *uLength* ÷ 4 elements.  


*pInputReal* &nbsp;&nbsp;\_In\_reads\_(uLength / 4)  
Type: XMVECTOR* __restrict  

  
This is where each element is the real component of a complex number. *pInputReal* must have at least *uLength* ÷ 4 elements.  


*pInputImaginary* &nbsp;&nbsp;\_In\_reads\_(uLength / 4)  
Type: XMVECTOR* __restrict  

  
This is where each element is the imaginary component of a complex number. *pInputImaginary* must have at least *uLength* ÷ 4 elements.  


*uLength* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Length of all the vectors in elements. *uLength* must be a power of 2 greater than or equal to 4.  


  
### Return value
Type: void
  
None.  
  
## Remarks  
  
All the buffer parameters must be 16-byte aligned. Audio data must be FLOAT32. The values of the *pOutput*, *pInputReal*, and *pInputImaginary* parameters must not overlap.  
  
## Requirements  
  
**Header:** xdsp.h
  

  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)

[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)
  
[Fast and Accurate Polar Fourier Transform](https://citeseerx.ist.psu.edu/viewdoc/download?doi=10.1.1.409.2516&rep=rep1&type=pdf) 


