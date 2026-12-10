---
author: M-Stahl
title: "ShapeFlowGraph (API contents)"
description: "ShapeFlowGraph APIs"
kindex: ShapeFlowGraph
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ShapeFlowGraph  

ShapeFlowGraph APIs
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [SetShapeAllocMixBufferCommand](./functions/setshapeallocmixbuffercommand.md) | Allocates a virtual mix buffer. |  
| [SetShapeDmaCommand](./functions/setshapedmacommand.md) | Initializes a SHAPE DMA command. |  
| [SetShapeEqCompCommand](./functions/setshapeeqcompcommand.md) | Initializes a SHAPE EQ/Comp command. |  
| [SetShapeFiltVolCommand](./functions/setshapefiltvolcommand.md) | Initializes a SHAPE FLTVOL command. |  
| [SetShapeSrcCommand function](./functions/shapeflowgraph_setshapesrccommand.md) | Initializes a SHAPE SRC command. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [SHAPE_FLOWGRAPH_ALLOC_MIXBUFFER_COMMAND](./structs/shape_flowgraph_alloc_mixbuffer_command.md) | Allocates a physical mix buffer for subsequent use. |  
| [SHAPE_FLOWGRAPH_COMMAND](./structs/shape_flowgraph_command.md) | Shape flowgraph command (union). |  
| [SHAPE_FLOWGRAPH_COMMAND_HEADER](./structs/shape_flowgraph_command_header.md) | Flowgraph command header. |  
| [SHAPE_FLOWGRAPH_DMA_COMMAND](./structs/shape_flowgraph_dma_command.md) | Indicates that data is to be moved between a mix buffer and system memory. |  
| [SHAPE_FLOWGRAPH_EQCOMP_COMMAND](./structs/shape_flowgraph_eqcomp_command.md) | Indicates that an equalizer/compression pass is needed. |  
| [SHAPE_FLOWGRAPH_FILTVOL_COMMAND](./structs/shape_flowgraph_filtvol_command.md) | Indicates that a filter/volume pass is needed. |  
| [SHAPE_FLOWGRAPH_SRC_COMMAND](./structs/shape_flowgraph_src_command.md) | Indicates that a sample rate conversion (SRC) pass is needed. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [SHAPE_FLOWGRAPH_COMMAND_TYPE](./enums/shape_flowgraph_command_type.md) | Flowgraph command type. |  
| [SHAPE_MIXBUFFER_ATTENUATION](./enums/shape_mixbuffer_attenuation.md) | Attenuation applied to a mix buffer (for allocation). |  

