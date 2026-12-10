---
author: M-Stahl
title: "SHAPE_FLOWGRAPH_EQCOMP_COMMAND"
description: "Indicates that an equalizer/compression pass is needed."
kindex: SHAPE_FLOWGRAPH_EQCOMP_COMMAND
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# SHAPE_FLOWGRAPH_EQCOMP_COMMAND  

Indicates that an equalizer/compression pass is needed.  

## Syntax  
  
```cpp
typedef struct SHAPE_FLOWGRAPH_EQCOMP_COMMAND {  
    UINT64 command : 5;
    UINT64 queued : 1;
    UINT64 disabled : 1;
    UINT64 error : 1;
    UINT64 reserved0 : 5;
    UINT64 contextId : 12;
    UINT64 inputMixBuffer : 13;
    UINT64 sideChainMixBuffer : 13;
    UINT64 outputMixBuffer : 13;
} SHAPE_FLOWGRAPH_EQCOMP_COMMAND  
```
  
### Members  
  
`command`  
Type: UINT64  
  
The SHAPE_FLOWGRAPH_COMMAND_TYPE_EQCOMP command from [SHAPE_FLOWGRAPH_COMMAND_TYPE](../enums/shape_flowgraph_command_type.md).  
  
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
  
`sideChainMixBuffer`  
Type: UINT64  
  
Output mix buffer for channel 1 (normally right).  
  
`outputMixBuffer`  
Type: UINT64  
  
Output mix buffer for channel 0 (normally left / mono).  
  
## Remarks  
  
The *EQComp* command is dispatched to the EQComp hardware block for execution. The input data for the EQComp block is a mix buffer. The sidechain data for any specified EQComp block is also a mix buffer. The output of the EQComp always goes to a mix buffer. Each command will correspond to the output processing of one channel of 128 samples audio frame at 48 kHz.  
  
## Requirements  
  
**Header:** shapeflowgraph.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also 
[ACP Overview](../features\console\audio\overviews/acp-overview.md)

[SHAPE Overview](../features\console\audio\overviews/shape-overview.md)

[shapeflowgraph](../reference\audio\shapeflowgraph/shapeflowgraph_members.md)
  
  



