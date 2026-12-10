---
author: M-Stahl
title: "XApuCommandId"
description: "Defines the base command parameters to be sent and received from XAPU. All other commands are expanded from this type."
kindex: XApuCommandId
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuCommandId  
  
Defines the base command parameters to be sent and received from XAPU. All other commands are expanded from this type.  
  
## Syntax  
  
```cpp
typedef struct XApuCommandId {  
    XApuCommandType type;  
    uint32_t streamIndex;  
    uint32_t sequence;  
    XApuCommandOptions options;  
    void* context;  
} XApuCommandId  
```
  
### Members  
  
*type*  
Type: [XApuCommandType](../enums/xapucommandtype.md)  
  
Command type to instruct the hardware how to process the associated data in this command.  
  
*streamIndex*  
Type: uint32_t  
  
Index of the stream. The value should be between 0 and [XApuConnectInputParameters::maxStreamCount](../functions/xapuconnect.md) - 1. Every stream should have a unique index value and the caller is responsible for assigning this value.  
  
*sequence*  
Type: uint32_t  
  
This value is untouched by XAPU and it up to the caller how to use it. It can be used as a command sequence number that shall increase with time to track packets as they come out from the result queue. XAPU will not rearrange the packets' order according to this sequence number, nor will it return an error if this number goes backwards or if there is a gap from a previous value.  
  
*options*  
Type: [XApuCommandOptions](../enums/xapucommandoptions.md)  
  
Command options. Some options can be applied to all command types like [XApuCommandOptions::SignalOnCompletion](../enums/xapucommandoptions.md), others work for a specific command type like [XApuCommandOptions::Flush](../enums/xapucommandoptions.md) and [XApuCommandOptions::Decoder](../enums/xapucommandoptions.md).  
  
*context*  
Type: void*  
  
An optional place holder for user data that XAPU will pass around internally, as is, from the enqueue command stage all the way to the dequeue result stage. The caller is free to pass any data that will fit within the 64-bit unsigned value such as timestamps.  
  
## Remarks  
  
Used by [XApuCommandId](./xapucommandid.md) to define the base command parameters sent and received from the XAPU. All other commands are expanded from this type. For more information about decode and convert activate processing parameters, see [XApuDecodeConvertActivateCommand](./xapudecodeconvertactivatecommand.md) and [XApuDecodeConvertCommand](./xapudecodeconvertcommand.md). For information about submitting a command to the XAPU input queue, see [XApuEnqueueCommand](../functions/xapuenqueuecommand.md).  
  
## Requirements  
  
**Header:** xapu.h  
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XApuDequeueResult](../functions/xapudequeueresult.md)  
[XApuResult](./xapuresult.md)  
[XAPU](../reference\audio\xapu/xapu_members.md)  



