---
author: M-Stahl
title: "Interleave"
description: "This function interleaves audio samples such that all samples corresponding to a specified frame are contiguous."
kindex: Interleave
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Interleave  

This function interleaves audio samples so that all samples that correspond to a specified frame are contiguous.  

## Syntax  
  
```cpp
void DSP::Interleave(  
         XMVECTOR* __restrict pOutput,  
         const XMVECTOR* __restrict pInput,  
         const size_t uChannelCount,  
         const size_t uFrameCount  
)  
```  
  
### Parameters  
  
*pOutput* &nbsp;&nbsp;\_Out\_writes\_((uChannelCount * uFrameCount) / 4)  
Type: XMVECTOR* __restrict  

  
Caller-provided array of XMVECTOR elements that receives the samples in interleaved form. It cannot overlap *pInput*, and it must have at least (*uChannelCount* × *uFrameCount*) ÷ 4 elements.  


*pInput* &nbsp;&nbsp;\_In\_reads\_((uChannelCount * uFrameCount) / 4)  
Type: XMVECTOR* __restrict  

  
Caller-provided array of XMVECTOR elements that supplies audio samples in deinterleaved form. It cannot overlap *pOutput*, and it must have at least (*uChannelCount* × *uFrameCount*) ÷ 4 elements.  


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
  
For example, the audio of the form [LLLRRR] becomes [LRLRLR]. For more information about Interleave classes and members, see [Interleave Class](/previous-versions/microsoft-robotics/bb842567(v%3Dmsdn.10)). For information about the Deinterleave function, see [Deinterleave](./deinterleave.md). 
  
## Requirements  
  
**Header:** xdsp.h
  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[xdsp](../reference\audio\xdsp/xdsp_members.md)

[Game for Windows and the DirectX SDK blog](https://walbourn.github.io/xdsp-h-digital-signal-processing-helper-functions/)

[Microsoft Audio/Video Interleaved](https://wiki.multimedia.cx/index.php/Microsoft_Audio/Video_Interleaved)
  
  



