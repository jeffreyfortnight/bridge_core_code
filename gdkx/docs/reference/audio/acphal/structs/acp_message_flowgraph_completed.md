---
author: M-Stahl
title: "ACP_MESSAGE_FLOWGRAPH_COMPLETED"
description: "Flowgraph completed message."
kindex: ACP_MESSAGE_FLOWGRAPH_COMPLETED
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_FLOWGRAPH_COMPLETED  

*Flowgraph completed* message.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_FLOWGRAPH_COMPLETED {  
    APU_ADDRESS flowgraph;  
} ACP_MESSAGE_FLOWGRAPH_COMPLETED  
```
  
### Members  
  
*flowgraph*  
Type: APU_ADDRESS  
  
Physical address of the flowgraph that completed.  
  
## Remarks

This structure is used in the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration. It is also used in the `ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED` message. The message indicates that the current flowgraph is completed.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


