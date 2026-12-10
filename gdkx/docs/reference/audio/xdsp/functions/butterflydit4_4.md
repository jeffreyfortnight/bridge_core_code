---
author: M-Stahl
title: "ButterflyDIT4_4"
description: "Don't use; internal use only."
kindex: ButterflyDIT4_4
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ButterflyDIT4_4  

Don't use; internal use only. 

## Syntax  
  
```cpp
void ButterflyDIT4_4(  
         XMVECTOR& r0,  
         XMVECTOR& r1,  
         XMVECTOR& r2,  
         XMVECTOR& r3,  
         XMVECTOR& i0,  
         XMVECTOR& i1,  
         XMVECTOR& i2,  
         XMVECTOR& i3,  
         const XMVECTOR* __restrict pUnityTableReal,  
         const XMVECTOR* __restrict pUnityTableImaginary,  
         size_t uStride,  
         const bool fLast  
)  
```  
  
### Parameters  
  
*r0* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*r1* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*r2* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*r3* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*i0* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*i1* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only. 


*i2* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only.  


*i3* &nbsp;&nbsp;\_Inout\_  
Type: XMVECTOR&  

  
Don't use; internal use only.  


*pUnityTableReal* &nbsp;&nbsp;\_In\_reads\_(uStride * 4)  
Type: XMVECTOR* __restrict  

Don't use; internal use only.   
  

*pUnityTableImaginary* &nbsp;&nbsp;\_In\_reads\_(uStride * 4)  
Type: XMVECTOR* __restrict  
  
  
Don't use; internal use only.   

*uStride* &nbsp;&nbsp;\_In\_  
Type: size_t  

  
Don't use; internal use only. 
 

*fLast* &nbsp;&nbsp;\_In\_  
Type: bool  

  
Don't use; internal use only.  


  
### Return value
Type: void
  
Don't use; internal use only.  
  
## Remarks  
  
Don't use; internal use only.

XDSP uses DirectXMath based digital signal processing (DSP) functions for audio, which they are primarily FFT. All buffer parameters must be 16-byte aligned. For more information about the DirectXMath API and library, see [DirectXMath](/windows/win32/dxmath/directxmath-portal).   
 
## Requirements  
  
 **Header:** xdsp.h
 
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)
  
  
[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)

[FFTInitializeUnityTable](./fftinitializeunitytable.md)

  



