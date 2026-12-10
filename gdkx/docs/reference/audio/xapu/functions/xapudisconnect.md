---
author: M-Stahl
title: "XApuDisconnect"
description: "Disconnects from the hardware server and release all resources allocated during XApuConnect."
kindex: XApuDisconnect
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuDisconnect  
  
Disconnects from the hardware server and release all resources allocated during [XApuConnect](../structs/xapuconnectoutputparameters.md).  
  
## Syntax  
  
```cpp
HRESULT XApuDisconnect(  
         XApuHandle handle  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: XApuHandle  
  
Handle returned by calling [XApuConnect](../structs/xapuconnectoutputparameters.md).  
  
### Return value  
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, returns an error code.  
  
## Remarks  
  
In addition to disconnecting from the hardware server, this call will also free [XApuConnectOutputParameters::baseData](../structs/xapuconnectoutputparameters.md) and close the [XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) handle.  
  
If [XApuDisconnect](./xapudisconnect.md) is called before all the enqueued commands are processed, it will release all the resources and return this error code [XAPU_E_PENDING_RESULTS](../enums/xapuerrors.md).  
  
The caller must wait for the result of the last command being enqueued before calling [XApuDisconnect](./xapudisconnect.md), otherwise a catastrophic failure might happen in the hardware which will disable other active XAPU clients.  
  
It is not recommended to call [XApuConnect](../structs/xapuconnectoutputparameters.md) and [XApuDisconnect](./xapudisconnect.md) often to start and stop streams as those calls are time consuming and could also lead to resource losses due to memory fragmentation. Instead [XApuConnect](../structs/xapuconnectoutputparameters.md) should be called once upon initialization of the streaming session, then [XApuCommandType::Activate](../enums/xapucommandtype.md) and [XApuCommandType::Deactivate](../enums/xapucommandtype.md) should be used to start and stop streams during streaming. At the end of the streaming session, [XApuDisconnect](./xapudisconnect.md) should be called. This is true for all XAPU clients.  
  
## Requirements  
  
**Header:** xapu.h  
  
**Library:** xapu.lib  
  
**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [XAPU overview](../features\console\audio\overviews/xapu-overview.md)

## See also  
[XApuConnect](./xapudisconnect.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



