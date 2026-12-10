---
author: M-Stahl
title: "XApuCommandType"
description: "Defines the command types that will be performed on a single stream."
kindex: XApuCommandType
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuCommandType  
  
Defines the command types that will be performed on a single stream.  
  
## Syntax  
  
```cpp
enum class XApuCommandType  : uint32_t  
{  
    None = 0,  
    Activate = 1,  
    Deactivate = 2,  
    Process = 3,  
    Notify = 4,  
    Reset = 5,  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| None | Invalid command type. |  
| Activate | Activates and initializes a single stream for processing. |  
| Deactivate | Deactivates and releases single stream resources. |  
| Process | Processes single stream input data to generate an output. |  
| Notify | Not used |  
| Reset | Resets a single stream decode and/or convert engines to its original activated state. This command will put the decoder and converter in their original state activation by using the same original activation parameters like channelCount and startPitch. It is up to the caller to use [XApuCommandType::Reset](./xapucommandtype.md) or not during seeking, looping or splicing two streams, but when used the caller must submit preroll data to avoid the transient effect in the output. |  
  
## Remarks  
  
This enumeration determines activate and deactivate processes such as decode, convert, and decode-convert. It releases a process resource during deactivate. It sends a notification of its status of the current active processor. It also resets a process to its original activated state.  
  
## Requirements  
  
**Header:** xapu.h
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  
[XApuCommandId](../structs/xapucommandid.md)  
[XApuDequeueResult](../functions/xapudequeueresult.md)  
[XApuEnqueueCommand](../functions/xapuenqueuecommand.md)  



