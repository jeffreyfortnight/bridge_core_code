---
author: M-Stahl
title: "ACP_MESSAGE_ERROR"
description: "Error message from the ACP."
kindex: ACP_MESSAGE_ERROR
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# ACP_MESSAGE_ERROR  

Error message from the ACP.  

## Syntax  
  
```cpp
typedef struct ACP_MESSAGE_ERROR {  
    HRESULT errorCode; 
    UINT32 additionalData;  
} ACP_MESSAGE_ERROR  
```
  
### Members  
  
*errorCode*  
Type: HRESULT  
  
Error code.  
  
*additionalData*  
Type: UINT32  
  
Additional data relevant to the error.  
  
## Remarks

Values returned in *errorCode* have the following meanings.

| *errorCode* | Description |
| --- | --- |
| ACP_E_ALREADY_ALLOCATED | The data is already allocated. |
| ACP_E_ALREADY_CONNECTED | The instance is already connected to the ACP. |
| ACP_E_ALREADY_REGISTERED | Already registered. |
| ACP_E_INVALID_COMMAND | The command is not valid; *additionalData* contains the `commandId`. |
| ACP_E_INVALID_COMMAND_TYPE | The command type is not valid. (See the [ACP_COMMAND_TYPE](../enums/acp_command_type.md) enumeration.)  |
| ACP_E_INVALID_CONTEXT_DATA | The context data is not valid. |
| ACP_E_INVALID_FLOWGRAPH | The specified flowgraph is not valid. Examine the flowgraph entry headers; invalid entries have the error bit set. |
| ACP_E_INVALID_MESSAGE_TYPE | The message type is not valid. |
| ACP_E_INVALID_XMA_CONTEXT | The index of the XMA context is not valid. |
| ACP_E_MESSAGE_ALREADY_REGISTERED | The message type cannot be registered because it is already registered. |
| ACP_E_MESSAGE_NOT_REGISTERED | The message type cannot be unregistered because it is not registered. |
| ACP_E_NOT_ALLOCATED | The data was not allocated. |
| ACP_E_NOT_CONNECTED | The instance is not connected to the ACP. |
| ACP_E_NOT_REGISTERED | Not registered. |
| ACP_E_QUEUE_FULL | The command queue is full. |
| ACP_E_STILL_CONNECTED | The attempted operation cannot be made while connected to the ACP. |
| ACP_E_XMA_PARSER_ERROR | The XMA context generated a parser error; *additionalData* contains the index of the XMA context. |
| ACP_E_CORE_UNHANDLED_EXCEPTION | The core has encountered an unhandled exception and has now crashed/hung. |


This structure is used by the `ACP_MESSAGE_TYPE_ERROR` message. This structure is also used by the [ACP_MESSAGE_TYPE](../enums/acp_message_type.md) structure.

In the event of receiving an `ACP_E_CORE_UNHANDLED_EXCEPTION` code, it is advised for **all** existing ACP client objects to be destroyed and for allocated SHAPE contexts to be freed using [AcpHalReleaseShapeContexts](../functions/acphalreleaseshapecontexts.md). New SHAPE contexts and ACP client objects should be allocated/created again as needed using [AcpHalAllocateShapeContexts](../functions/acphalallocateshapecontexts.md) and [AcpHalCreate](../functions/acphalcreate.md) respectively.

## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE_TYPE](../enums/acp_message_type.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  


