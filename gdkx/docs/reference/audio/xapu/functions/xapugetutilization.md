---
author: M-Stahl
title: "XApuGetUtilization"
description: "Gets the current utilization values of the hardware server for the specified process type and number of channels."
kindex: XApuGetUtilization
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuGetUtilization  
  
Gets the current utilization values of the hardware server for the specified process type and number of channels.
  
## Syntax  
  
```cpp
HRESULT XApuGetUtilization(  
         XApuProcessType processType,  
         uint32_t channelCount,  
         XApuUtilization* utilization  
)  
```  
  
### Parameters  
  
*processType* &nbsp;&nbsp;\_In\_  
Type: [XApuProcessType](../enums/xapuprocesstype.md)  
  
Single process or chain of processes that the XAPU performs.  
  
*channelCount* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
Number of channels.  
  
*utilization* &nbsp;&nbsp;\_Outptr\_  
Type: [XApuUtilization*](../structs/xapuutilization.md)  
  
Utilization parameters returned.  
  
### Return value  
  
Type: HRESULT
  
Returns `S_OK` if successful; otherwise, returns an error code.  
  
## Remarks  
  
This function uses the `processType` parameter to pass to the `XApuProcessType` enumeration. It uses the `channelCount` parameter for the specified process type and number of channels. It uses the `XApuUtilization` enumeration to define the utilization parameters returned. For more information, see [XApuUtilization](../structs/xapuutilization.md).  
  
## Requirements  
  
**Header:** xapu.h  
  
**Library:** xapu.lib  
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XApuProcessType](../enums/xapuprocesstype.md)  
[XApuUtilization](../structs/xapuutilization.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  


