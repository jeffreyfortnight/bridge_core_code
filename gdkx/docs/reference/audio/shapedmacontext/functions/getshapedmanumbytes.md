---
author: M-Stahl
title: "GetShapeDmaNumBytes"
description: "Gets the number of bytes in the audio buffer."
kindex: GetShapeDmaNumBytes
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeDmaNumBytes  

Gets the number of bytes in the audio buffer.  

## Syntax  
  
```cpp
UINT32 GetShapeDmaNumBytes(  
         const SHAPE_DMA_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  
  
### Return value
Type: UINT32
  
Number of bytes in the audio buffer.  
  
## Remarks  
  
The full size of the Direct Memory Access (DMA) buffer (in bytes) is calculated as follows: 

```cpp
fullBufferSizeInBytes = 128 * 4 * numChannels * numFrames  
```
DMA buffers are circular and contain de-interleaved samples in 128-sample blocks. Each sample is either a 32-bit floating-point value or a 32-bit signed integer.  

For more information about DMA, see the [DMA](shape-overview.md#ID4EWC) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md).  
  
## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)  
  



