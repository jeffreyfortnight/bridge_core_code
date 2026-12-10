---
author: M-Stahl
title: "SHAPE_FLOWGRAPH_COMMAND"
description: "Shape flowgraph command (union)."
kindex: SHAPE_FLOWGRAPH_COMMAND
ms.topic: reference
edited: 06/27/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FLOWGRAPH_COMMAND  

Shape flowgraph command (union).  

## Syntax  
  
```cpp
union SHAPE_FLOWGRAPH_COMMAND {  
    UINT64 entry;  
    SHAPE_FLOWGRAPH_COMMAND_HEADER header;  
    SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND allocMixBuffer;  
    SHAPE_FLOWGRAPH_SRC_COMMAND src;  
    SHAPE_FLOWGRAPH_EQCOMP_COMMAND eqComp;  
    SHAPE_FLOWGRAPH_FILTVOL_COMMAND filtVol;  
    SHAPE_FLOWGRAPH_DMA_COMMAND dma;  
}  
```
  
### Members  
  
`entry`  
Type: UINT64  
  
Entry number.  
  
`header`  
Type: SHAPE_FLOWGRAPH_COMMAND_HEADER
  
A [SHAPE_FLOWGRAPH_COMMAND_HEADER](./shape_flowgraph_command_header.md).  
  
`allocMixBuffer`  
Type: SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND 
  
A [SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND](./shape_flowgraph_alloc_mixbuffer_command.md).  
  
`src`  
Type: SHAPE_FLOWGRAPH_SRC_COMMAND 
  
A [SHAPE_FLOWGRAPH_SRC_COMMAND](./shape_flowgraph_src_command.md).  
  
`eqComp`  
Type: SHAPE_FLOWGRAPH_EQCOMP_COMMAND 
  
A [SHAPE_FLOWGRAPH_EQCOMP_COMMAND](./shape_flowgraph_eqcomp_command.md).  
  
`filtVol`  
Type: SHAPE_FLOWGRAPH_FILTVOL_COMMAND
  
A [SHAPE_FLOWGRAPH_FILTVOL_COMMAND](./shape_flowgraph_filtvol_command.md).  
  
`dma`  
Type: SHAPE_FLOWGRAPH_DMA_COMMAND  
  
A [SHAPE_FLOWGRAPH_DMA_COMMAND](./shape_flowgraph_dma_command.md).

## Remarks
To utilize Scalable Hardware Audio Processing (SHAPE), a title would normally create a SHAPE flowgraph. For more information, refer to the XMA utilities section in the [ACP Overview](../features\console\audio\overviews/acp-overview.md). A SHAPE flowgraph is an array of commands (one per SHAPE block) and accompanying context data, which effectively describes the order of operations of the individual blocks and the data they operate on. The ACP (Audio Control Processor) uses the data in the flowgraph to properly schedule the operations within the SHAPE blocks.

The list of commands sent to the SHAPE hardware for processing is referred to as a flowgraph.

The execution list is a list of meta commands that are processed by the SHAPE audio processor. Because the SHAPE audio processor is programmable and flexible, the format and function of the execution list is flexible. Some of the meta commands have implicit data, while others have explicit arguments. The meta commands also specify where the specific SHAPE hardware blocks get their input and write their output through the use of the mix buffers. The mix buffers are allocated by the hardware.  
  
## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also 
[SHAPE Overview](../features\console\audio\overviews/shape-overview.md) 

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



