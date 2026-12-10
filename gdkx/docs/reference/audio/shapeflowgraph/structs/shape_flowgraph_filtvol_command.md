---
author: M-Stahl
title: "SHAPE_FLOWGRAPH_FILTVOL_COMMAND"
description: "Indicates that a filter/volume pass is needed."
kindex: SHAPE_FLOWGRAPH_FILTVOL_COMMAND
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FLOWGRAPH_FILTVOL_COMMAND  

Indicates that a filter/volume pass is needed.  

## Syntax  
  
```cpp
typedef struct SHAPE_FLOWGRAPH_FILTVOL_COMMAND {  
    UINT64 command : 5;
    UINT64 queued : 1;
    UINT64 disabled : 1;
    UINT64 error : 1;
    UINT64 reserved0 : 5;
    UINT64 contextId : 12;
    UINT64 inputMixBuffer : 13;
    UINT64 outputMixBuffer : 13;
    UINT64 reserved1 : 13;
} SHAPE_FLOWGRAPH_FILTVOL_COMMAND  
```
  
### Members  
  
`command`  
Type: UINT64  
  
The SHAPE_FLOWGRAPH_COMMAND_TYPE_FILTVOL command from [SHAPE_FLOWGRAPH_COMMAND_TYPE](../enums/shape_flowgraph_command_type.md).  
  
`queued`  
Type: UINT64  
  
Internal process flag: 1 == inserted into internal command queue, 0 == still waiting.  
  
`disabled`  
Type: UINT64  
  
Flag to disable the pass.  
  
`error`  
Type: UINT64  
  
Command is invalid. It is set by the Audio Control Processor (ACP). 
  
`reserved0`  
Type: UINT64  
  
Reserved.  
  
`contextId`  
Type: UINT64  
  
Context ID.  
  
`inputMixBuffer`  
Type: UINT64  
  
Output mix buffer for channel 0 (normally left / mono).  
  
`outputMixBuffer`  
Type: UINT64  
  
Output mix buffer for channel 0 (normally left / mono).  
  
`reserved1`  
Type: UINT64  
  
Reserved.  
  
## Remarks  
  
The *FLTVOL* command is dispatched to the FLTVOL hardware block for execution. The input data for the specified FLTVOL block is a mix buffer. The output of the FLTVOL always goes to a mix buffer. Each command will correspond to the output processing of one channel of 128 samples audio frame at 48 kHz.  
  
## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also
[ACP Overview](../features\console\audio\overviews/acp-overview.md)

[SHAPE Overview](../features\console\audio\overviews/shape-overview.md)

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



