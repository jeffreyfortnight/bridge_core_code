---
author: M-Stahl
title: "IAcpHal (API contents)"
description: "Allows interaction with the ACP."
kindex: IAcpHal
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# IAcpHal  

The IAcpHal interface defines the methods listed below. To use them, create an instance of the IACPHAL interface, with [AcpHalCreate](../../functions/acphalcreate.md).  

## Syntax  
  
```cpp  
class IAcpHal  
```  
  
## Public methods  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [IAcpHal::Connect](./methods/iacphal_connect.md) | Connects to the ACP. |  
| [IAcpHal::Disconnect](./methods/iacphal_disconnect.md) | Disconnects from the ACP. |  
| [IAcpHal::GetNumMessages](./methods/iacphal_getnummessages.md) | Returns the number of messages in the message queue. |  
| [IAcpHal::PopMessage](./methods/iacphal_popmessage.md) | Returns the oldest message in the ACP message queue, and then removes the message from the queue. |  
| [IAcpHal::SubmitCommand](./methods/iacphal_submitcommand.md) | Submits a command to the ACP. |  


## Requirements  
  
**Header:** acphal.h
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[acphal](../reference\audio\acphal/acphal_members.md)
  
  
  



