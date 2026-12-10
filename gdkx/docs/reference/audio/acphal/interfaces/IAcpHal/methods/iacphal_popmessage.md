---
author: M-Stahl
title: "IAcpHal::PopMessage"
description: "Returns the oldest message in the ACP message queue, and then removes the message from the queue."
kindex: IAcpHal
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IAcpHal::PopMessage  

Returns the oldest message in the ACP message queue, and then removes the message from the queue.   

## Syntax  
  
```cpp
bool PopMessage(  
        ACP_MESSAGE * message
)  
```  
  
### Parameters  
  
*message*  
Type: [ACP_MESSAGE*](../../../structs/acp_message.md)

A copy of the oldest message in the queue.
  
### Return value  
Type: bool
  
If a message is available and was returned, the method returns true; otherwise, the method returns false.
  
## Remarks  
  
The message is copied to the memory pointed to by the *message* parameter. The message uses the [ACP_MESSAGE](../../../structs/acp_message.md) structure.

To determine the number of messages in the message queue, use the [GetNumMessages](./iacphal_getnummessages.md) method.
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[ACP_MESSAGE](../../../structs/acp_message.md)  
[GetNumMessages](./iacphal_getnummessages.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)



