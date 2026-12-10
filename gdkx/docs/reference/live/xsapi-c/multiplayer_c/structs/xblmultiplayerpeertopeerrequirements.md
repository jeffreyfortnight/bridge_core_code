---
author: joannaleecy
title: "XblMultiplayerPeerToPeerRequirements"
description: "Represents requirements for a connection between session members."
kindex: XblMultiplayerPeerToPeerRequirements
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerPeerToPeerRequirements  

Represents requirements for a connection between session members.  

## Syntax  
  
```cpp
typedef struct XblMultiplayerPeerToPeerRequirements {  
    uint64_t LatencyMaximum;  
    uint64_t BandwidthMinimumInKbps;  
} XblMultiplayerPeerToPeerRequirements  
```
  
### Members  
  
*LatencyMaximum*  
Type: uint64_t  
  
The maximum latency, in milliseconds, for the peer-to-peer connection.
  
*BandwidthMinimumInKbps*  
Type: uint64_t  
  
The minimum bandwidth, in kilobits per second, for the peer-to-peer connection.
  
## Member of
  
[XblMultiplayerSessionConstants](../functions/xblmultiplayersessionconstantssetpeertopeerrequirements.md)
  
## Argument of
  
[XblMultiplayerSessionConstantsSetPeerToPeerRequirements](../functions/xblmultiplayersessionconstantssetpeertopeerrequirements.md)
  
## Requirements  
  
**Header:** multiplayer_c.h
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  



