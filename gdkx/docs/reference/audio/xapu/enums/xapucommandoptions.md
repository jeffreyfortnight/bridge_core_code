---
author: M-Stahl
title: "XApuCommandOptions"
description: "Define options for different command types."
kindex: XApuCommandOptions
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuCommandOptions  

Define options for different command types.

## Syntax  
  
```cpp
enum class XApuCommandOptions  : uint32_t  
{  
    None = 0,  
    SignalOnCompletion = 1,  
    Flush = 2,  
    Decoder = 4,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | No options are set.   |  
| SignalOnCompletion | This flag can be applied to all command types and when set, [XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) is signaled when the result of the command is ready. To use this flag, the caller must set [XApuConnectOptions::EnableResultReadyEvent](../functions/xapuconnect.md) in [XApuConnect](../functions/xapuconnect.md). Please refer to the [XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) description. |  
| Flush | Release output data if available without waiting for more input data. This flag works with [XApuProcessType::Process](./xapuprocesstype.md) only, otherwise it will be ignored. This flag can be used with [XApuProcessType::DecodeConvertOpus](./xapuprocesstype.md) and [XApuProcessType::ConvertPCM](./xapuprocesstype.md) only. |  
| Decoder | When set it will reset the decoder in [XApuProcessType::DecodeConvertOpus](./xapuprocesstype.md) processing mode only. This flag works with [XApuCommandType::Reset](./xapucommandtype.md) only, otherwise it will be ignored. This flag can be used to reset the decoder only in a decode-convert case during seeking. It is up to the caller to use [XApuCommandType::Reset](./xapucommandtype.md) with the [XApuCommandOptions::Decoder](./xapucommandoptions.md) flag during seeking, looping or splicing two streams, but when used the caller must submit preroll data to avoid the transient effect in the output. |  
  
## Remarks  
  
This enumeration uses the [XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) method to signal when the result of the command is ready. The decoder command uses the [XApuProcessType::DecodeConvertOpus](./xapuprocesstype.md) method only. Otherwise, the Opus decoder will be reset using the [XApuCommandType::Reset](./xapucommandtype.md) method.

When the Decoder flag is used with the Reset command, it will not erase the data that has already been decoded but is still waiting to be processed into the HSRC.

## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also 
[XApuCommandId](../structs/xapucommandid.md)  
[XApuConnectOutputParameters](../structs/xapuconnectoutputparameters.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



