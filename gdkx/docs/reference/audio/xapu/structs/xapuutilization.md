---
author: M-Stahl
title: "XApuUtilization"
description: "Defines utilization parameters."
kindex: XApuUtilization
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuUtilization  
  
Defines utilization parameters.  
  
## Syntax  
  
```cpp
typedef struct XApuUtilization {  
    uint32_t availableStreamCount;  
    uint32_t maximumStreamCount;  
} XApuUtilization  
```
  
### Members  
  
*availableStreamCount*  
Type: uint32_t  
  
The number of streams that are available to be processed by the audio hardware server.  
  
*maximumStreamCount*  
Type: uint32_t  
  
The maximum number of streams that can be processed by the audio hardware server.  
  
## Remarks
  
Used by `XApuUtilization` to define utilization parameters. `XApuGetUtilization` gets the current utilization values of the audio hardware accelerator for the specified process type and number of channels. For more information about the parameters of this function, see [XApuGetUtilization](../functions/xapugetutilization.md).  
  
## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XApuCommandType](../enums/xapucommandtype.md)  
[XApuPorcessType](../enums/xapuprocesstype.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  


