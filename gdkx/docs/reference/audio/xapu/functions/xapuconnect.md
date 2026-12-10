---
author: M-Stahl
title: "XApuConnect"
description: "Establishes a connection and allocate the necessary resources for an Audio Processing Unit (XAPU)."
kindex: XApuConnect
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XApuConnect  
  
Establishes a connection and allocate the necessary resources for an Audio Processing Unit (XAPU).  
  
## Syntax  
  
```cpp
HRESULT XApuConnect(  
         XApuConnectInputParameters* params,  
         XApuConnectOutputParameters* data,  
         XApuHandle* handle  
)  
```
  
### Parameters  
  
*params* &nbsp;&nbsp;\_In\_  
Type: [XApuConnectInputParameters*](../structs/xapuconnectinputparameters.md)  
  
Parameters passed to XApuConnect to allocated resources.  
  
*data* &nbsp;&nbsp;\_Out\_  
Type: [XApuConnectOutputParameters*](../structs/xapuconnectoutputparameters.md)  
  
Parameters returned by XApuConnect.  
  
*handle* &nbsp;&nbsp;\_Outptr\_  
Type: XApuHandle*  
  
Pointer to an XAPU handle returned. This handle is used to indicate which XAPU instance to manipulate when calling other XAPU APIs.  
  
### Return value  
  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code.  
  
## Remarks  
  
The caller must specify an [XApuProcessType](../enums/xapuprocesstype.md) for the XAPU client to perform. An instance of an XAPU can work with one type of process during its lifetime. To perform two or more different processes, two or more XAPU instances must be instantiated.  
  
Inside the [XApuConnectInputParameters](../structs/xapuconnectinputparameters.md), the caller must specify the following:  
* Maximum number of streams the XAPU is expected to process simultaneously.  
* Maximum number of queued commands for each stream.  
* Total required memory allocation for all commands and streams. This includes total allocations for input, output and processing data across the maximum number of streams times queued commands per stream.  
  
If the call succeeded, the [XApuConnectOutputParameters::baseData](../structs/xapuconnectoutputparameters.md) parameter will point to a memory chunk that the caller should use to pass input data and retrieve the output data of the streams. It is up to the caller to partition and recycle this memory chunk. The allocation will be freed upon [XApuDisconnect](./xapudisconnect.md) call.  
  
[XApuConnectOutputParameters::resultReadyEvent](../structs/xapuconnectoutputparameters.md) will contain a Win32 event handle when [XApuConnectOptions::EnableResultReadyEvent](../enums/xapuconnectoptions.md) is set. This handle will be closed upon an [XApuDisconnect](./xapudisconnect.md) call.  
  
This handle will be closed upon a [XApuDisconnect](./xapudisconnect.md) call.  
  
It is not recommended to call [XapuConnect](../structs/xapuconnectoutputparameters.md) and [XApuDisconnect](./xapudisconnect.md) often to start and stop streams as those calls are time consuming and could also lead to resource losses due to memory fragmentation. Instead [XapuConnect](../structs/xapuconnectoutputparameters.md) should be called once upon initialization of the streaming session, then [XApuCommandType::Activate](../enums/xapucommandtype.md) and [XApuCommandType::Deactivate](../enums/xapucommandtype.md) should be used to start and stop streams during streaming. At the end of the streaming session, [XApuDisconnect](./xapudisconnect.md) should be called. This is true for all XAPU clients.
  
## Requirements  
  
**Header:** xapu.h
  
**Library:** xapu.lib
  
**Supported platforms:** Xbox Series X&#124;S  
  

## Conceptual documentation

- [XAPU overview](../features\console\audio\overviews/xapu-overview.md)

## See also  
[XAPU](../reference\audio\xapu/xapu_members.md)  
[XApuDecodeConvertCommand](../structs/xapudecodeconvertcommand.md)  
[XApuDequeueResult](./xapudequeueresult.md)  
[XApuEnqueueCommand](./xapuenqueuecommand.md)  
[XApuGetResultCount](./xapugetresultcount.md)  



