---
author: M-Stahl
title: "XAPU (API contents)"
description: "XAPU APIs"
kindex: XAPU
ms.topic: article
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: private
---

# XAPU  

XAPU APIs

  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [XApuConnect](./functions/xapuconnect.md) | Establishes a connection and allocate the necessary resources for an Audio Processing Unit (XAPU). |  
| [XApuDequeueResult](./functions/xapudequeueresult.md) | Retrieves an [XApuResult](./structs/xapuresult.md) from the results queue, if available. |  
| [XApuDisconnect](./functions/xapudisconnect.md) | Disconnects from the hardware server and release all resources allocated during [XApuConnect](./functions/xapuconnect.md). |  
| [XApuEnqueueCommand](./functions/xapuenqueuecommand.md) | Submits a single command to the XAPU command queue. |  
| [XApuGetResultCount](./functions/xapugetresultcount.md) | Returns the number of [XApuResult](./structs/xapuresult.md) in the results queue. |  
| [XApuGetUtilization](./functions/xapugetutilization.md) | Gets the current utilization values of the hardware server for the specified process type and number of channels. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [XApuCommandId](./structs/xapucommandid.md) | Defines the base command parameters to be sent and received from XAPU. All other commands are expanded from this type. |  
| [XApuConnectInputParameters](./structs/xapuconnectinputparameters.md) | Parameters passed to [XApuConnect](./functions/xapuconnect.md) to allocated resources. |  
| [XApuConnectOutputParameters](./structs/xapuconnectoutputparameters.md) | Parameters returned by [XApuConnect](./functions/xapuconnect.md). |  
| [XApuDecodeConvertActivateCommand](./structs/xapudecodeconvertactivatecommand.md) | Defines decode or decode-convert activation parameters |  
| [XApuDecodeConvertCommand](./structs/xapudecodeconvertcommand.md) | Defines decode or decode-convert processing parameters |  
| [XApuResult](./structs/xapuresult.md) | Defines a result returned by the XAPU. |  
| [XApuUtilization](./structs/xapuutilization.md) | Defines utilization parameters. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XApuCommandOptions](./enums/xapucommandoptions.md) | Define options for different command types. |  
| [XApuCommandType](./enums/xapucommandtype.md) | Defines the command types that will be performed on a single stream. |  
| [XApuConnectOptions](./enums/xapuconnectoptions.md) | Define options for different command types. |  
| [XApuProcessType](./enums/xapuprocesstype.md) | Defines the processing types that will be performed by XAPU client(s). |  
| [XApuStateOptions](./enums/xapustateoptions.md) | Defines the current state of the processing engine. |  
| [XAPU Errors](./enums/xapuerrors.md) | This topic lists the errors that can be returned by any of the XAPU APIs. |  

