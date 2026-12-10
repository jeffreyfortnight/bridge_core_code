---
author: M-Stahl
title: "ACP_MESSAGE_SHAPE_COMMAND_BLOCKED"
description: "SHAPE command (SRC or DMA) context is blocked."
kindex: ACP_MESSAGE_SHAPE_COMMAND_BLOCKED
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_SHAPE_COMMAND_BLOCKED  

SHAPE command (SRC or DMA) context is blocked.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_SHAPE_COMMAND_BLOCKED {  
    UINT32 contextIndex;  
    APU_ADDRESS flowgraph;  
} ACP_MESSAGE_SHAPE_COMMAND_BLOCKED  
```
  
### Members  
  
*contextIndex*  
Type: UINT32  
  
Index of the blocked context.  
  
*flowgraph*  
Type: APU_ADDRESS  
  
Physical address of the blocked flowgraph.  
  
## Remarks

This structure is used in the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration. It is also used in the `ACP_MESSAGE_TYPE_SRC_BLOCKED` and `ACP_MESSAGE_TYPE_DMA_BLOCKED` messages. For a Sample Rate Convertor (SRC) context, the message indicates that the context is waiting for source data. For a Direct Memory Access (DMA) context, the message indicates that the context is waiting for source data or that the output buffer is full.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


