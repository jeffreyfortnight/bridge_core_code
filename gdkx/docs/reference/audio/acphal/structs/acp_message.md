---
author: M-Stahl
title: "ACP_MESSAGE"
description: "Message from the ACP."
kindex: ACP_MESSAGE
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE  

Message from the ACP.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE {  
    UINT32 type;  
    UINT32 droppedMessageCount;  
    UINT32 usec;  
    union  
    {  
        ACP_MESSAGE_AUDIO_FRAME_START audioFrameStart;  
        ACP_MESSAGE_FLOWGRAPH_COMPLETED flowgraphCompleted;  
        ACP_MESSAGE_SHAPE_COMMAND_BLOCKED shapeCommandBlocked;  
        ACP_MESSAGE_COMMAND_COMPLETED commandCompleted;  
        ACP_MESSAGE_FLOWGRAPH_TERMINATED flowgraphTerminated;  
        ACP_MESSAGE_ERROR error;  
    };  
} ACP_MESSAGE  
```
  
### Members  
  
*type*  
Type: UINT32  
  
Message type; see [ACP_MESSAGE_TYPE](../enums/acp_message_type.md).  
  
*droppedMessageCount*  
Type: UINT32  
  
Count of messages dropped prior to this message.  
  
*usec*  
Type: UINT32  
  
The time this message was constructed.  
  
*audioFrameStart*  
Type: [ACP_MESSAGE_AUDIO_FRAME_START](./acp_message_audio_frame_start.md)  
  
An [ACP_MESSAGE_AUDIO_FRAME_START](./acp_message_audio_frame_start.md) message.  
  
*flowgraphCompleted*  
Type: [ACP_MESSAGE_FLOWGRAPH_COMPLETED](./acp_message_flowgraph_completed.md)  
  
An [ACP_MESSAGE_FLOWGRAPH_COMPLETED](./acp_message_flowgraph_completed.md) message.  
  
*shapeCommandBlocked*  
Type: [ACP_MESSAGE_SHAPE_COMMAND_BLOCKED](./acp_message_shape_command_blocked.md)  
  
An [ACP_MESSAGE_SHAPE_COMMAND_BLOCKED](./acp_message_shape_command_blocked.md) message.  
  
*commandCompleted*  
Type: [ACP_MESSAGE_COMMAND_COMPLETED](./acp_message_command_completed.md)  
  
An [ACP_MESSAGE_COMMAND_COMPLETED](./acp_message_command_completed.md) message.  
  
*flowgraphTerminated*  
Type: [ACP_MESSAGE_FLOWGRAPH_TERMINATED](./acp_message_flowgraph_terminated.md)  
  
An [ACP_MESSAGE_FLOWGRAPH_TERMINATED](./acp_message_flowgraph_terminated.md) message.  
  
*error*  
Type: [ACP_MESSAGE_ERROR](./acp_message_error.md)  
  
An [ACP_MESSAGE_ERROR](./acp_message_error.md) message.  

## Remarks

To determine the type of the message, examine the *type* member.

To determine the number of messages in the message queue, use the [GetNumMessages](../interfaces/IAcpHal/methods/iacphal_getnummessages.md) method. To obtain the oldest message from the queue, use the [PopMessage](../interfaces/IAcpHal/methods/iacphal_popmessage.md) method.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[GetNumMessages](../interfaces/IAcpHal/methods/iacphal_getnummessages.md)  
[PopMessage](../interfaces/IAcpHal/methods/iacphal_popmessage.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



