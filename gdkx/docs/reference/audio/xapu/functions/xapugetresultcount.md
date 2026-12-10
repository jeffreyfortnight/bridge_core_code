---
author: M-Stahl
title: "XApuGetResultCount"
description: "Returns the number of XApuResult in the results queue."
kindex: XApuGetResultCount
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuGetResultCount  
  
Returns the number of [XApuResult](../structs/xapuresult.md) in the results queue.  
  
## Syntax  
  
```cpp
uint32_t XApuGetResultCount(  
         XApuHandle handle,  
         uint32_t* totalResultCount  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: XApuHandle  
  
Handle returned by calling [XApuConnect](../structs/xapuconnectoutputparameters.md).  
  
*totalResultCount* &nbsp;&nbsp;\_Out\_opt\_  
Type: uint32_t*  
  
Number of [XApuResult](../structs/xapuresult.md) structures in the output/results queue of the XAPU.  
  
### Return value  
  
Type: uint32_t
  
If there is no command submitted or there is no [XApuResult](../structs/xapuresult.md) ready, the output will be zero, otherwise the return value will be greater than zero. If the return value is greater than zero, the caller must call [XApuDequeueResult](./xapudequeueresult.md) for each [XApuResult](../structs/xapuresult.md) contained in the results queue.  
  
## Remarks  
  
This method will take a pointer to uint32_t to return the *totalResultCount* for the current session.  
  
This number represents the total results that have been processed since the session started and after [XApuConnect](../structs/xapuconnectoutputparameters.md) was called.  
  
This number will be one when the first [XApuDequeueResult](./xapudequeueresult.md) and it will keep increasing as more commands get processed and the results become available for consumption. This number will not go back to zero.  
  
## Requirements  
  
**Header:** xapu.h  
  
**Library:** xapu.lib  
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  



