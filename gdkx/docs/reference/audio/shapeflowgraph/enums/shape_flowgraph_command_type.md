---
author: M-Stahl
title: "SHAPE_FLOWGRAPH_COMMAND_TYPE"
description: "Flowgraph command type."
kindex: SHAPE_FLOWGRAPH_COMMAND_TYPE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FLOWGRAPH_COMMAND_TYPE  

Flowgraph command type.   

## Syntax  
  
```cpp
enum SHAPE_FLOWGRAPH_COMMAND_TYPE    
{  
    SHAPE_FLOWGRAPH_COMMAND_TYPE_ALLOCMIXBUFFER = 0x01,  
    SHAPE_FLOWGRAPH_COMMAND_TYPE_SRC = 0x02,  
    SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP = 0x04,  
    SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL = 0x08,  
    SHAPE_FLOWGRAPH_COMMAND_TYPE_DMA = 0x10  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_FLOWGRAPH_COMMAND_TYPE_ALLOCMIXBUFFER | Allocate a mix buffer |  
| SHAPE_FLOWGRAPH_COMMAND_TYPE_SRC | Sample Rate Convertor (SRC) |  
| SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP | EQ compressor |  
| SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL | Filter volume |  
| SHAPE_FLOWGRAPH_COMMAND_TYPE_DMA | DMA |  
  
## Remarks

This enumeration is used by the ``GetMixBufferID`` function. For more information about the allocation of mix buffer instances, see [SetShapeAllocMixBufferCommand](../functions/setshapeallocmixbuffercommand.md) and [SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND](../structs/shape_flowgraph_alloc_mixbuffer_command.md). For information about the best practices for constructing audio flowgraphs, see [Getting into SHAPE: Best practices for constructing audio flowgraphs](../features\console\audio\overviews/best-practices-audio-flowgraph-construction.md). 

## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also

[ACP Overview](../features\console\audio\overviews/acp-overview.md)

[SHAPE Overview](../features\console\audio\overviews/shape-overview.md)

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



