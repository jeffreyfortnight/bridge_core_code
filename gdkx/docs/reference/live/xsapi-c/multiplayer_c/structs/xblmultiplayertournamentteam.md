---
author: joannaleecy
title: "XblMultiplayerTournamentTeam"
description: "Represents a team in a tournament. DEPRECATED. This structure will be removed in a future release."
kindex: XblMultiplayerTournamentTeam
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerTournamentTeam  

Represents a team in a tournament. DEPRECATED. This structure will be removed in a future release.  

## Syntax  
  
```cpp
typedef struct XblMultiplayerTournamentTeam {  
    const char* TeamId;  
    XblMultiplayerSessionReference TeamSessionReference;  
} XblMultiplayerTournamentTeam  
```
  
### Members  
  
*TeamId*  
Type: const char*  
  
ID of the team.
  
*TeamSessionReference*  
Type: [XblMultiplayerSessionReference](../functions/xblmultiplayersessionreferencecreate.md)  
  
Session reference of the session the team is in.
  
## Requirements  
  
**Header:** multiplayer_c.h
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  



