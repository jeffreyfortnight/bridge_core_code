---
author: joannaleecy
title: "XblMultiplayerPeerToHostRequirements"
description: "Represents requirements for each connection between a host candidate and session members."
kindex: XblMultiplayerPeerToHostRequirements
ms.topic: reference
edited: 00/00/0000
quality: good
applies-to: pc-gdk
ms.date: '08/01/2022'
permissioned-type: public
---

# XblMultiplayerPeerToHostRequirements  

Represents requirements for each connection between a host candidate and session members.  

## Syntax  
  
```cpp
typedef struct XblMultiplayerPeerToHostRequirements {  
    uint64_t LatencyMaximum;  
    uint64_t BandwidthDownMinimumInKbps;  
    uint64_t BandwidthUpMinimumInKbps;  
    XblMultiplayerMetrics HostSelectionMetric;  
} XblMultiplayerPeerToHostRequirements  
```
  
### Members  
  
*LatencyMaximum*  
Type: uint64_t  
  
The maximum latency, in milliseconds, of the upstream (peer-to-host) connection.
  
*BandwidthDownMinimumInKbps*  
Type: uint64_t  
  
The minimum bandwidth, in kilobits per second, of the downstream (host-to-peer) connection.
  
*BandwidthUpMinimumInKbps*  
Type: uint64_t  
  
The minimum bandwidth, in kilobits per second, of the upstream (peer-to-host) connection.
  
*HostSelectionMetric*  
Type: [XblMultiplayerMetrics](../enums/xblmultiplayermetrics.md)  
  
The metric used to select the host.
  
## Remarks  
  
For more information, see [Target session initialization and QoS](../services\multiplayer\matchmaking\concepts/live-matchmaking-target-session.md).
  
## Member of
  
[XblMultiplayerSessionConstants](../functions/xblmultiplayersessionconstantssetpeertopeerrequirements.md)
  
## Argument of
  
[XblMultiplayerSessionConstantsSetPeerToHostRequirements](../functions/xblmultiplayersessionconstantssetpeertohostrequirements.md)
  
## Requirements  
  
**Header:** multiplayer_c.h
  
## See also  
[multiplayer_c](../reference\live\xsapi-c\multiplayer_c/multiplayer_c_members.md)  
  
  



