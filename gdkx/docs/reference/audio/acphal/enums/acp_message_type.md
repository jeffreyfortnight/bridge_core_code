---
author: M-Stahl
title: "ACP_MESSAGE_TYPE"
description: "Enumerates the ACP message types."
kindex: ACP_MESSAGE_TYPE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_TYPE  

Enumerates the ACP message types.   

## Syntax  
  
```cpp
enum ACP_MESSAGE_TYPE    
{  
    ACP_MESSAGE_TYPE_AUDIO_FRAME_START = 0x01,  
    ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED = 0x02,  
    ACP_MESSAGE_TYPE_SRC_BLOCKED = 0x04,  
    ACP_MESSAGE_TYPE_DMA_BLOCKED = 0x08,  
    ACP_MESSAGE_TYPE_COMMAND_COMPLETED = 0x10,  
    ACP_MESSAGE_TYPE_FLOWGRAPH_TERMINATED = 0x20,  
    ACP_MESSAGE_TYPE_ERROR = 0x40,  
    ACP_MESSAGE_TYPE_DISCONNECTED = 0x80,  
    ACP_MESSAGE_TYPE_MASK = 0xff  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| ACP_MESSAGE_TYPE_AUDIO_FRAME_START | Start of an audio frame. |  
| ACP_MESSAGE_TYPE_FLOWGRAPH_COMPLETED | Current flowgraph has completed. |  
| ACP_MESSAGE_TYPE_SRC_BLOCKED | SRC context is blocked and waiting for the source data. |  
| ACP_MESSAGE_TYPE_DMA_BLOCKED | DMA context is blocked and waiting for the source data. |  
| ACP_MESSAGE_TYPE_COMMAND_COMPLETED | A command has completed. This notification occurs only if the command has a non-zero `commandId`. |  
| ACP_MESSAGE_TYPE_FLOWGRAPH_TERMINATED | The current flowgraph was terminated due to an error. |  
| ACP_MESSAGE_TYPE_ERROR | An unspecified error occurred. |  
| ACP_MESSAGE_TYPE_DISCONNECTED | Disconnected from the ACP; no data is associated with this message. |  
| ACP_MESSAGE_TYPE_MASK | Bit mask of all messages; not an actual message. |  
  
## Remarks

This enumeration is used in the [ACP_MESSAGE](../structs/acp_message.md) structure. It is also used in the [ACP_COMMAND_MESSAGE](../structs/acp_command_message.md) structure.

For more information on flowgraphs, see the [Flowgraph parsing in Overview of ACP](acp-overview.md#ID4EHF). 
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE](../structs/acp_message.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


