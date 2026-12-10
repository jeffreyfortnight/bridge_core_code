---
author: M-Stahl
title: "XApuDequeueResult"
description: "Retrieves an XApuResult from the results queue, if available."
kindex: XApuDequeueResult
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuDequeueResult  
  
Retrieves an [XApuResult](../structs/xapuresult.md) from the results queue, if available.  
  
## Syntax  
  
```cpp
HRESULT XApuDequeueResult(  
         XApuHandle handle,  
         XApuResult* commandResult  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: XApuHandle  
  
Handle returned by calling [XApuConnect](../structs/xapuconnectoutputparameters.md).  
  
*commandResult* &nbsp;&nbsp;\_Out\_  
Type: [XApuResult*](../structs/xapuresult.md)  
  
Result returned from the XAPU.  
  
### Return value  
  
Type: HRESULT  
  
Returns S_OK if successful; otherwise, returns an error code.    
  
## Remarks  
  
Retrieves an [XApuResult](../structs/xapuresult.md) from the results queue if available, otherwise the call will [XAPU_E_PENDING_RESULTS](../enums/xapuerrors.md). This call will return quickly as there is very little processing done under the hood. This call is thread safe, however there is no performance advantage to call it from more than one thread.  
  
If the hardware server is in a bad state, [XApuEnqueueCommand](./xapuenqueuecommand.md) will return [XAPU_E_DEVICE_FATAL_ERROR](../enums/xapuerrors.md) error code. In this case all XAPU clients should be disconnected and reconnected again.  
  
If this method fails, a descriptive error code will be returned.  
  
## Requirements  
  
**Header:** xapu.h
  
**Library:** xapu.lib
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  
[XApuEnqueueCommand](./xapuenqueuecommand.md)  
[XApuGetResultCount](./xapugetresultcount.md)  



