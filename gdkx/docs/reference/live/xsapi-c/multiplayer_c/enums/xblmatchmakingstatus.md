---
author: joannaleecy
title: "XblMatchmakingStatus"
description: "Defines values that indicate the status of a matchmaking request for a session."
kindex: XblMatchmakingStatus
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMatchmakingStatus  

Defines values that indicate the status of a matchmaking request for a session.    

## Syntax  
  
```cpp
enum class XblMatchmakingStatus  : uint32_t  
{  
    Unknown,  
    None,  
    Searching,  
    Expired,  
    Found,  
    Canceled  
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| Unknown | The server returned an unrecognized response. |  
| None | The matchmaking search is not specified. This status is optional and requires the `clientMatchmaking` capability. |  
| Searching | The matchmaking search is still searching. |  
| Expired | The matchmaking search has expired. |  
| Found | The matchmaking search found a session. |  
| Canceled | The matchmaking search was canceled. |  
  
## Member of
  
[XblMultiplayerMatchmakingServer](../structs/xblmultiplayermatchmakingserver.md)
  
## Requirements  
  
**Header:** multiplayer_c.h
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  


