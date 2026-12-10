---
author: M-Stahl
title: "ACP_FLOWGRAPH_TERMINATED_REASON"
description: "The reasons flowgraph processing was terminated."
kindex: ACP_FLOWGRAPH_TERMINATED_REASON
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_FLOWGRAPH_TERMINATED_REASON  

The reasons flowgraph processing was terminated.   

## Syntax  
  
```cpp
enum ACP_FLOWGRAPH_TERMINATED_REASON    
{  
    ACP_FLOWGRAPH_TERMINATED_REASON_INVALID_GRAPH,  
    ACP_FLOWGRAPH_TERMINATED_TIME_EXCEEDED,  
    ACP_FLOWGRAPH_TERMINATED_DISCONNECT  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| ACP_FLOWGRAPH_TERMINATED_REASON_INVALID_GRAPH | The flowgraph is invalid. |  
| ACP_FLOWGRAPH_TERMINATED_TIME_EXCEEDED | The flowgraph did not complete before the end of the audio frame. |  
| ACP_FLOWGRAPH_TERMINATED_DISCONNECT | The client disconnected before the flowgraph completed. |  
  
## Remarks

This enumeration is used by the [ACP_MESSAGE_FLOWGRAPH_TERMINATED](../structs/acp_message_flowgraph_terminated.md) structure. It provides the reasons for early termination of a flowgraph. For more details, see [Flowgraph parsing in Overview of ACP](acp-overview.md#ID4EHF).
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_FLOWGRAPH_TERMINATED](../structs/acp_message_flowgraph_terminated.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  


