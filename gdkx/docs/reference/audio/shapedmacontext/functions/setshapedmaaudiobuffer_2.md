---
author: M-Stahl
title: "SetShapeDmaAudioBuffer"
description: "Sets the DMA audio buffer."
kindex: SetShapeDmaAudioBuffer
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeDmaAudioBuffer  

Sets the DMA audio buffer. This is an overloaded function: one function accepts a virtual pointer, the other a physical address.  

## Syntax  
  
```cpp
HRESULT SetShapeDmaAudioBuffer(  
         SHAPE_DMA_CONTEXT* context,  
         APU_ADDRESS audioBuffer  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  

*audioBuffer* &nbsp;&nbsp;\_In\_  
Type: APU_ADDRESS  
  
Physical address of the buffer.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  
  
## Remarks

You can prevent blocked Direct Memory Access (DMA) commands by ensuring that your audio buffer is sufficiently large and that data is streamed at regular intervals (related to the buffer size). For example, if you are streaming four hardware frames at a time, ensure that some multiple of those frames (at least double-buffered at eight frames) are in the buffer so the hardware can write ahead of the title's read pointer. Alternatively, you could enforce emptying of the buffer before submitting the next flowgraph (consume, update DMA read pointer, and then submit the flowgraph). For more details, see [Blocked commands](shape-overview.md#ID4EBGAC) in [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).
  
## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)
  



