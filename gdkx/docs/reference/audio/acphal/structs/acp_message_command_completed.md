---
author: M-Stahl
title: "ACP_MESSAGE_COMMAND_COMPLETED"
description: "An ACP command has completed."
kindex: ACP_MESSAGE_COMMAND_COMPLETED
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_COMMAND_COMPLETED  

An ACP command has completed.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_COMMAND_COMPLETED {  
    UINT32 commandType;  
    UINT64 commandId;  
    UINT32 audioFrame;  
} ACP_MESSAGE_COMMAND_COMPLETED  
```
  
### Members  
  
*commandType*  
Type: UINT32  
  
Type of the completed command.  
  
*commandId*  
Type: UINT64  
  
ID of the completed command. It is a UINT64 to support passing a pointer as the command ID.  
  
*audioFrame*  
Type: UINT32  
  
The audio frame at the moment the command was completed.  
  
## Remarks

This structure is used in the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) enumeration. It is also used in the `ACP_MESSAGE_TYPE_AUDIO_FRAME_START` message. The message indicates that an ACP command is completed. Notification occurs only if the command has a non-zero `commandId`.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  


