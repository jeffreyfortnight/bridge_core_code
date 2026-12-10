---
author: M-Stahl
title: "XApuConnectOptions"
description: "Define options for different command types."
kindex: XApuConnectOptions
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuConnectOptions  

Define options for different command types.    

## Syntax  
  
```cpp
enum class XApuConnectOptions  : uint32_t  
{  
    None = 0,  
    DisableFifoOrdering = 1,  
}  
```  

## Constants  
  
| Constant | Description |
| --- | --- |
| None | No options are set. |  
| DisableFifoOrdering | By default, the order of the output results matches the input command order. If this flag is set, the order of results might change. For a single stream the output results always matches the input command order. This out of order mismatch happens to results from diffrent streams only. If this flag is set then XApuResult(s) will be available immediately after being processed by the hardware server, otherwise the hardware server will reorder the results which add additional latency. |  
| DeinterleavedInput | When set, the input data provided must be deinterleaved. This only applies to [XApuProcessType::ConvertPCM](./xapuprocesstype.md) |  
| DeinterleavedOutput | When set, the output decoder/converted data will be deinterleaved |  
| EnableResultReadyEvent | When set, [XApuConnect](../functions/xapuconnect.md) will return a valid [XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) if succeeded |  
  
## Remarks
This enumeration defines the connect options. The output results order matches the input command order. If the `DisableFifoOrdering` flag is set, the order might be changed for results with `XApuCommandID::streamIndex` structure. The `DisableFifoOrdering` flag has no effect when XAPU is processing one stream. This is because the results will be in the same order as the command order.  
  
## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  
[XApuConnectInputParameters](../structs/xapuconnectinputparameters.md)  
[XApuCommandId](../structs/xapucommandid.md)  



