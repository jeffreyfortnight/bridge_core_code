---
author: M-Stahl
title: "IAcpHal::Disconnect"
description: "Disconnects from the ACP."
kindex: IAcpHal::Disconnect
ms.topic: reference
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IAcpHal::Disconnect  

Disconnects from the ACP.   

## Syntax  
  
```cpp
HRESULT Disconnect(  
)  
```  
  
### Parameters  
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S_OK`. If the method fails, it returns one of the following codes (partial list):  

| Return code | Description |  
| --- | --- |  
| ACP_E_NOT_CONNECTED | This instance is not connected to the ACP. |  
  
## Remarks  
  
[PopMessage](./iacphal_popmessage.md) is the only method that can be called after this method. If a message queue was created during the [Connect](../reference\audio\acphal\interfaces\IAcpHal/iacphal.md) call, and if the message type **ACP_MESSAGE_TYPE_DISCONNECTED** was registered for, it will be the last message sent by the ACP. When the disconnected message is received, the ACP no longer references any resources allocated by this instance.  
  
## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[Connect](../reference\audio\acphal\interfaces\IAcpHal/iacphal.md)  
[AcpHal](../reference\audio\acphal/acphal_members.md)  



