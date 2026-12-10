---
author: M-Stahl
title: "IAcpHal::GetNumMessages"
description: "Returns the number of messages in the message queue."
kindex: IAcpHal::GetNumMessages
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IAcpHal::GetNumMessages  

Returns the number of messages in the message queue.   

## Syntax  
  
```cpp
UINT32 GetNumMessages(  
)  
```  
  
### Parameters  
  
This method has no parameters.
  
### Return value  
Type: UINT32
  
The number of messages in the queue.   
  
## Remarks  
  
The value returned is the number of messages in the queue at a precise point in time. This value will likely be accurate only for a brief period. The caller is guaranteed that the number of messages in the queue will never be less than the value returned, although it could certainly be greater. To obtain a message from the queue, use the [PopMessage](./iacphal_popmessage.md) method.  
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[PopMessage](./iacphal_popmessage.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)
  



