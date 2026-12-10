---
author: M-Stahl
title: "XApuStateOptions"
description: "Defines the current state of the processing engine."
kindex: XApuStateOptions
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuStateOptions  
  
Defines the current state of the processing engine.  
  
## Syntax  
  
```cpp
enum class XApuStateOptions  : uint32_t  
{  
    None = 0,  
    OutputReady = 1,  
    NeedMoreInput = 2,  
    MoreOutputAvailable = 4,  
    OutputSaturation = 8,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | No options are set.   |  
| OutputReady | Used for `XApuProcessType::ConvertPCM` and `XApuProcessType::DecodeConvertOpus` only.   |  
| NeedMoreInput | Used for `XApuProcessType::ConvertPCM` and `XApuProcessType::DecodeConvertOpus` only.   |  
| MoreOutputAvailable | Used for `XApuProcessType::ConvertPCM` and `XApuProcessType::DecodeConvertOpus` only.   |  
| OutputSaturation | Used for `XApuProcessType::ConvertPCM` and `XApuProcessType::DecodeConvertOpus` only.   |  
  
## Remarks  
  
Not all options are used for all [XApuProcessType](./xapuprocesstype.md). `XApuProcessType` is a single process or chain of processes that the Audio Processing Unit (APU) performs. `XApuResult` defines a result returned from the XAPU.  
  
## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XApuResult](../structs/xapuresult.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



