---
author: M-Stahl
title: "GetShapeSrcCommandType"
description: "Gets the current SRC command."
kindex: GetShapeSrcCommandType
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# GetShapeSrcCommandType  

Gets the current SRC command. 

## Syntax  
  
```cpp
SHAPE_SRC_COMMAND_TYPE GetShapeSrcCommandType(  
         const SHAPE_SRC_CONTEXT* context  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_In\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 
  
### Return value 

Type: SHAPE_SRC_COMMAND_TYPE
  
A member of the [SHAPE_SRC_COMMAND_TYPE](../enums/shape_src_command_type.md) enumeration. 
  
## Remarks 

The three SRC commands are as follows.

| Command | Action | 
| --- | --- | 
| `SHAPE_SRC_COMMAND_TYPE_START` | Perform normal processing and expect more audio data to follow the current flowgraph. | 
| `SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE` | Immediately stop processing the source XMA or PCM data. The SRC outputs a zeroed buffer for this frame. | 
| `SHAPE_SRC_COMMAND_TYPE_STOP_END` | Stop processing after the current packet. | 

For more details, see [SHAPE_SRC_COMMAND_TYPE](../enums/shape_src_command_type.md). 

To change the SRC command, use [SetShapeSrcCommand](./shapesrccontext_setshapesrccommand.md). 

SRC commands can be reported as blocked. For more information, see the [Blocked commands](shape-overview.md#ID4EBGAC) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 

## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



