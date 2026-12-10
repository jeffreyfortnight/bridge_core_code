---
author: sdgmiller
title: "IDXGIFactory2 (Xbox Series consoles)"
description: "An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions)."
kindex: IDXGIFactory2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory2 (Xbox Series consoles)  

An IDXGIFactory interface implements methods for generating DXGI objects (which handle full screen transitions).  

## Syntax  
  
```cpp  
class IDXGIFactory2 : public IDXGIFactory1  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetSharedResourceAdapterLuid](./methods/idxgifactory2_getsharedresourceadapterluid.md) | Identifies the adapter on which a shared resource object was created. |  
| [IsWindowedStereoEnabled](./methods/idxgifactory2_iswindowedstereoenabled.md) | Determines whether to use stereo mode. |  
| [RegisterOcclusionStatusEvent](./methods/idxgifactory2_registerocclusionstatusevent.md) | Registers to receive notification of changes in occlusion status by using event signaling. |  
| [RegisterOcclusionStatusWindow](./methods/idxgifactory2_registerocclusionstatuswindow.md) | Registers an application window to receive notification messages of changes of occlusion status. |  
| [RegisterStereoStatusEvent](./methods/idxgifactory2_registerstereostatusevent.md) | Registers to receive notification of changes in stereo status by using event signaling. |  
| [RegisterStereoStatusWindow](./methods/idxgifactory2_registerstereostatuswindow.md) | Registers an application window to receive notification messages of changes of stereo status. |  
| [UnregisterOcclusionStatus](./methods/idxgifactory2_unregisterocclusionstatus.md) | Unregisters a window or an event to stop it from receiving notification when occlusion status changes. |  
| [UnregisterStereoStatus](./methods/idxgifactory2_unregisterstereostatus.md) | Unregisters a window or an event to stop it from receiving notification when stereo status changes. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  
  


