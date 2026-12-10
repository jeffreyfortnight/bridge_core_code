---
author: M-Stahl
title: "SetShapePcmMode"
description: "Sets the PCM mode."
kindex: SetShapePcmMode
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapePcmMode  

Sets the PCM mode.  

## Syntax  
  
```cpp
HRESULT SetShapePcmMode(  
         SHAPE_PCM_CONTEXT* context,  
         SHAPE_PCM_MODE mode  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_PCM_CONTEXT*](../structs/shape_pcm_context.md)  

  
Pointer to a [SHAPE_PCM_CONTEXT](../structs/shape_pcm_context.md) structure.  


*mode* &nbsp;&nbsp;  
Type: [SHAPE_PCM_MODE](../enums/shape_pcm_mode.md)  

  
One member of the [SHAPE_PCM_MODE](../enums/shape_pcm_mode.md) enumeration.  


  
### Return value
Type: HRESULT
  
HRESULT success or error code.   
  
## Remarks

The Sample Rate Convertor (SRC) operates in either mono or stereo mode. The Pulse Code Modulation (PCM) data is read from memory and converted to a common 24-bit fixed-point format for sample rate conversion. The output is written to either one or two mix buffers depending on the mode. Stereo data is stored in memory as an interleaved stream of 16-bit data with the left channel in the least significant 16 bits of each 32-bit word and the right channel in the most significant 16 bits. In stereo mode, the PCM data is read and simultaneously de-interleaved. The left channel data (even-numbered samples) is processed and output to one mix buffer and the right channel data (odd-numbered samples) is written to a second mix buffer.
  
## Requirements  
  
**Header:** shapepcmcontext.h 
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  

[Overview of ACP](../features\console\audio\overviews/acp-overview.md)  
[Overview of Shape](../features\console\audio\overviews/shape-overview.md)
[shapepcmcontext](../reference\audio\shapepcmcontext/shapepcmcontext_members.md)
  
  



