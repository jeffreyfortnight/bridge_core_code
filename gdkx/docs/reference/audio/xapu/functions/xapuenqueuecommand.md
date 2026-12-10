---
author: M-Stahl
title: "XApuEnqueueCommand"
description: "Submits a single command to the XAPU command queue."
kindex: XApuEnqueueCommand
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuEnqueueCommand  
  
Submits a single command to the XAPU command queue.  
  
## Syntax  
  
```cpp
HRESULT XApuEnqueueCommand(  
         XApuHandle handle,  
         XApuCommandId* command,  
         uint32_t* totalCommandCount  
)  
```  
  
### Parameters  
  
*handle* &nbsp;&nbsp;\_In\_  
Type: XApuHandle  
  
Handle returned by calling [XApuConnect](../structs/xapuconnectoutputparameters.md).  
  
*command* &nbsp;&nbsp;\_In\_  
Type: [XApuCommandId*](../structs/xapucommandid.md)  
  
Command to submit to the XAPU input queue.  
  
*totalCommandCount* &nbsp;&nbsp;\_Out\_opt\_  
Type: uint32_t*  
  
Total command count, returned.  
  
### Return value  
  
Type: HRESULT  
  
Returns S_OK if successful; otherwise, returns an error code.  
  
## Remarks  
  
This call will be fast as it will not allocate resources or process data and just sends the command to the hardware server. This call will return [XAPU_E_QUEUE_FULL](../enums/xapuerrors.md) if there are [XApuConnectInputParameters::maxQueuedCommandsPerStream](../structs/xapuconnectinputparameters.md) commands under processing. To avoid this error, the caller must retrieve one or more result(s) via [XApuDequeueResult](./xapudequeueresult.md). This call is thread safe, i.e. it is possible to submit commands from multiple threads, however there is no performance advantage to call it from more than one thread.  
  
This call will also take a pointer to uint32_t to return the *totalCommandCount* for the current session. This number represents the total commands that have been submitted successfully since the session started and after [XApuConnect](../structs/xapuconnectoutputparameters.md) was called. This number will not go back to zero.  
  
If the hardware server is in a bad state, [XApuEnqueueCommand](./xapuenqueuecommand.md) will return the [XAPU_E_DEVICE_FATAL_ERROR](../enums/xapuerrors.md) error code. In this case, all XAPU clients should be disconnected and reconnected again.  
    
If this method fails, a descriptive error code will be returned.  
  
The following table maps each [XApuCommandType](../enums/xapucommandtype.md) to the struct type that should be passed to **XApuEnqueueCommand**:  

| XApuCommandType | Struct Type |  
| --- | --- |  
| XApuCommandType::Activate | [XApuDecodeConvertActivateCommand](../structs/xapudecodeconvertactivatecommand.md) |  
| XApuCommandType::Deactivate | [XApuCommandId](../structs/xapucommandid.md) |  
| XApuCommandType::Process | [XApuDecodeConvertCommand](../structs/xapudecodeconvertcommand.md) |  
| XApuCommandType::Notify | [XApuCommandId](../structs/xapucommandid.md) |  
| XApuCommandType::Reset | [XApuCommandId](../structs/xapucommandid.md) |  
  
## Requirements  
  
**Header:** xapu.h  
  
**Library:** xapu.lib  
  
**Supported platforms:** Xbox Series X&#124;S  
  
## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  



