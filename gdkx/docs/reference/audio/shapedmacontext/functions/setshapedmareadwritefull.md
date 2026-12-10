---
author: M-Stahl
title: "SetShapeDmaReadWriteFull"
description: "Sets the read and write pointers and buffer-full flag in a single atomic operation."
kindex: SetShapeDmaReadWriteFull
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeDmaReadWriteFull  

Sets the read and write pointers and buffer-full flag in a single atomic operation.  

## Syntax  
  
```cpp
HRESULT SetShapeDmaReadWriteFull(  
         SHAPE_DMA_CONTEXT* context,  
         SHAPE_DMA_READ_WRITE_FULL readWriteFull  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  

*readWriteFull* &nbsp;&nbsp;  
Type: [SHAPE_DMA_READ_WRITE_FULL](../structs/shape_dma_read_write_full.md)  
  
32-bit value that contains the read pointer, the write pointer, and the buffer-full flag. Refer to the [SHAPE_DMA_READ_WRITE_FULL](../structs/shape_dma_read_write_full.md) structure.  
  
### Return value
Type: HRESULT
  
HRESULT success or error code.  
  
## Remarks  
  
This atomic operation guarantees that the three values are in sync. 

Any additional Scalable Hardware Audio Processing Engine (SHAPE) processing is performed by reading and writing to temporary mix buffers. The processing performed is controlled by the Audio Control Processor (ACP), which itself is driven by the application through the [AcpHal](../../acphal/acphal_members.md) API. These processes include equalizing, compression, filter scaling, and volume scaling.  

## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SHAPE_DMA_READ_WRITE_FULL](../structs/shape_dma_read_write_full.md)  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)  
  


