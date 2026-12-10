---
author: M-Stahl
title: "ACP_MESSAGE_FLOWGRAPH_TERMINATED"
description: "Flowgraph terminated message."
kindex: ACP_MESSAGE_FLOWGRAPH_TERMINATED
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_FLOWGRAPH_TERMINATED  

*Flowgraph terminated* message.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_FLOWGRAPH_TERMINATED {  
    APU_ADDRESS flowgraph;  
    UINT32 numCommandsCompleted;  
    UINT32 reason;  
} ACP_MESSAGE_FLOWGRAPH_TERMINATED  
```
  
### Members  
  
*flowgraph*  
Type: APU_ADDRESS  
  
Physical address of the flowgraph.  
  
*numCommandsCompleted*  
Type: UINT32  
  
Number of completed commands in the flowgraph.  
  
*reason*  
Type: UINT32  
  
Reason for the termination. Refer to [ACP_FLOWGRAPH_TERMINATED_REASON](../enums/acp_flowgraph_terminated_reason.md).  
  
## Remarks

This structure is used in the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration. It is also used in the `ACP_MESSAGE_TYPE_FLOWGRAPH_TERMINATED` message. The message indicates that the current flowgraph was terminated.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_FLOWGRAPH_TERMINATED_REASON](../enums/acp_flowgraph_terminated_reason.md)  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


