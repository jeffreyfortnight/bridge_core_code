---
author: M-Stahl
title: "GetShapeDmaTimestamp"
description: "Gets the DMA time stamp."
kindex: GetShapeDmaTimestamp
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeDmaTimestamp  

Gets the Direct Memory Access (DMA) time stamp.  

## Syntax  
  
```cpp
UINT32 GetShapeDmaTimestamp(  
         const SHAPE_DMA_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_DMA_CONTEXT*](../structs/shape_dma_context.md)  
  
Pointer to a [SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md) structure.  
  
### Return value
Type: UINT32
  
The DMA time stamp.  
  
## Remarks  
  
The time stamp is a counter that is reset to zero at the beginning of each flowgraph. It indicates the order of processing of each block. The time stamp is set on a context when processing is complete and the context is write-enabled.  

For more information on flowgraphs, see [Flowgraphs](acp-overview.md#ID4EVB).
  
## Requirements  
  
**Header:** shapedmacontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[SHAPE_DMA_CONTEXT](../structs/shape_dma_context.md)  
[ShapeDmaContext](../reference\audio\shapedmacontext/shapedmacontext_members.md)  
  


