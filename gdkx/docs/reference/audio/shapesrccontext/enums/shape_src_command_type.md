---
author: M-Stahl
title: "SHAPE_SRC_COMMAND_TYPE"
description: "SRC commands."
kindex: SHAPE_SRC_COMMAND_TYPE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_SRC_COMMAND_TYPE  

Sample Rate Convertor (SRC) commands. 

## Syntax  
  
```cpp
enum SHAPE_SRC_COMMAND_TYPE    
{  
    SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE,  
    SHAPE_SRC_COMMAND_TYPE_START,  
    SHAPE_SRC_COMMAND_TYPE_STOP_END  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE | The SRC stops sending processed input samples to the mix buffer and outputs zeros. The SRC also stops reading the source data. | 
| SHAPE_SRC_COMMAND_TYPE_START | The SRC reads data from the beginning of the buffer and loops until told to stop. If looping is not set, the SRC attempts to play from the beginning to the end of the buffer, ignoring the loop endpoints. | 
| SHAPE_SRC_COMMAND_TYPE_STOP_END | The SRC reads data from the buffer from its current point. Upon reaching the loop point, the SRC continues to play until the end of the buffer. | 

## Remarks

This enumeration is used by the [SetShapeSrcCommand](../functions/shapesrccontext_setshapesrccommand.md) and [GetShapeSrcCommandType](../functions/getshapesrccommandtype.md) functions. 

If the end of the buffer is reached before the end of the current audio frame, the SRC outputs zeros for the remainder of the frame. The SRC then sets the command field to `SHAPE_SRC_COMMAND_TYPE_STOP_IMMEDIATE`. 

SRC commands can be reported as blocked. For more information, see the [Blocked commands](shape-overview.md#ID4EBGAC) section of [Overview of SHAPE](../features\console\audio\overviews/shape-overview.md). 
  
## Requirements  
  
**Header:** shapesrccontext.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ShapeSrcContext](../reference\audio\shapesrccontext/shapesrccontext_members.md)
  



