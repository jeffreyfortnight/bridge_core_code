---
author: joannaleecy
title: "XblMultiplayerManagerGameSessionCorrelationId"
description: "Retrieves the correlation handle for the game session."
kindex: XblMultiplayerManagerGameSessionCorrelationId
ms.topic: reference
edited: 00/00/0000
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerManagerGameSessionCorrelationId  

Retrieves the correlation handle for the game session.  

## Syntax  
  
```cpp
const char* XblMultiplayerManagerGameSessionCorrelationId(  
)  
```  
  
### Parameters  
  
  
### Return value  
Type: const char*
  
The correlation handle for the game session, or null if a game session doesn't exist. The memory for the returned pointer remains valid until the next call to [XblMultiplayerManagerDoWork](./xblmultiplayermanagerdowork.md).
  
## Remarks  
  
This function retrieves the correlation handle for the game session. The correlation handle serves as an alias for the game session, allowing a game to refer to a game session by using only the correlation handle. The correlation handle can be used to query trace logs for entries that relate to the game session. For more information, see [Multiplayer concepts overview](../services\multiplayer\concepts/live-multiplayer-concepts-nav.md).
  
## Requirements  
  
**Header:** multiplayer_manager_c.h
  
**Library:** Microsoft.Xbox.Services.14x.GDK.C.lib
  
## See also  
[multiplayer_manager_c](../reference\live\xsapi-c\multiplayer_manager_c/multiplayer_manager_c_members.md)  
[XblMultiplayerManagerGameSessionSessionReference](./xblmultiplayermanagergamesessionsessionreference.md)
  
  



