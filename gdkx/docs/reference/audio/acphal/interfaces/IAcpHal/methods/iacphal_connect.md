---
author: M-Stahl
title: "IAcpHal::Connect"
description: "Connects to the ACP."
kindex: IAcpHal::Connect
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IAcpHal::Connect  

Connects to the ACP.   

## Syntax  
  
```cpp
HRESULT Connect(  
         UINT32 numCommands,  
         UINT32 numMessages  
)  
```  
  
### Parameters  
  
*numCommands* &nbsp;&nbsp;  
Type: UINT32  
  
Specifies the number of commands to be allocated in the ACP command queue. This value must be greater than zero and large enough to handle as many commands as were issued for each 2.67-ms audio frame.  

*numMessages* &nbsp;&nbsp;  
Type: UINT32  
  
Specifies the number of messages to be allocated in the ACP message queue. This value can be zero if the title does not process received messages. If *command completed* messages (see [ACP_MESSAGE_TYPE](../../../enums/acp_message_type.md)) have been registered for, there will be at least as many messages as there are commands. Typically, this message queue is processed less frequently than once per audio frame, so plan for several frame's worth of messages.  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S_OK`. If the method fails, it returns one of the following codes (partial list):  

| Return code | Description |  
| --- | --- |  
| E_INVALIDARG | One or more of the arguments are invalid, or the parameter *numCommands* is set to zero. |  
| E_OUTOFMEMORY | Memory allocation has failed. |  
| ACP_E_ALREADY_CONNECTED | Already connected to the ACP. |
| E_UNEXPECTED | An unexpected error occurred. |
| ACP_E_QUEUE_FULL | The ACP queue is full. |
| E_TIMEOUT | A timeout error has occurred. |

  
## Remarks  
  
Call this method before you call any other method in this interface. However, after calling [Disconnect](./iacphal_disconnect.md), you may call this method again. See also [SubmitCommand](./iacphal_submitcommand.md).

If the method fails from an error other than `E_INVALIDARG` or `ACP_E_ALREADY_CONNECTED`, it is advised for **all** existing ACP client objects to be destroyed and for allocated SHAPE contexts to be freed using [AcpHalReleaseShapeContexts](../../../functions/acphalreleaseshapecontexts.md). New SHAPE contexts and ACP client objects should be allocated/created again as needed using [AcpHalAllocateShapeContexts](../../../functions/acphalallocateshapecontexts.md) and [AcpHalCreate](../../../functions/acphalcreate.md) respectively.


## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[Disconnect](./iacphal_disconnect.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  
  



