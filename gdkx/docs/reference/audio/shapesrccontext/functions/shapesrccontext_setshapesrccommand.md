---
author: M-Stahl
title: "SetShapeSrcCommand"
description: "Sets the SRC command."
kindex: SetShapeSrcCommand
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SetShapeSrcCommand  

Sets the Sample Rate Convertor (SRC) command. 

## Syntax  
  
```cpp
HRESULT SetShapeSrcCommand(  
         SHAPE_SRC_CONTEXT* context,  
         SHAPE_SRC_COMMAND_TYPE command  
)  
```  
  
### Parameters  
  
*context* &nbsp;&nbsp;\_Inout\_  
Type: [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md)* 
  
Pointer to a [SHAPE_SRC_CONTEXT](../structs/shape_src_context.md) object. 

*command* &nbsp;&nbsp;  
Type: [SHAPE_SRC_COMMAND_TYPE](../enums/shape_src_command_type.md) 
  
A member of the [SHAPE_SRC_COMMAND_TYPE](../enums/shape_src_command_type.md) enumeration. 
  
### Return value 

Type: HRESULT
  
HRESULT success or error code.   
  
## Remarks

The three SRC commands are as follows.

| Command | Action | 
| --- | --- | 
| `SHAPE_SRC_COMMAND_TYPE_START` | Perform normal processing and expect more audio data to follow the current flowgraph. | 
| `SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE` | Immediately stop processing the source XMA or PCM data. The SRC outputs a zeroed buffer for this frame. | 
| `SHAPE_SRC_COMMAND_TYPE_STOP_END` | Stop processing after the current packet. | 

For more details, see [SHAPE_SRC_COMMAND_TYPE](../enums/shape_src_command_type.md). 

To get the current SRC command, use [GetShapeSrcCommandType](./getshapesrccommandtype.md). 

SRC commands can be reported as blocked. For more information, see the [Blocked commands](shape-overview.md#ID4EBGAC) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



