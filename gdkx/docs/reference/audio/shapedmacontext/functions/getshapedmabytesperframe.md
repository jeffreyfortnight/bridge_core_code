---
author: M-Stahl
title: "GetShapeDmaBytesPerFrame"
description: "Gets the number of bytes per frame."
kindex: GetShapeDmaBytesPerFrame
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeDmaBytesPerFrame  

Gets the number of bytes per frame.   

## Syntax  
  
```cpp
UINT32 GetShapeDmaBytesPerFrame(  
         const SHAPE_DMA_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  

### Return value
Type: UINT32
  
Number of bytes per frame.  
  
## Remarks

This function calculates the total number of bytes in a complete frame by multiplying the number of channels by the number of samples per frame and by the number of bytes per sample.  

In the Direct Memory Access (DMA) buffer structure, the driver can specify the maximum number of bytes per frame. When transmitting data, the host controller splits the data buffer into packets of this size.  

## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md)  
[DMA](shape-overview.md#ID4EWC)  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)  


