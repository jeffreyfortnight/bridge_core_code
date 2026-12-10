---
author: sdgmiller
title: "UnregisterStereoStatus (Xbox Series consoles)"
description: "Unregisters a window or an event to stop it from receiving notification when stereo status changes."
kindex: IDXGIFactory2::UnregisterStereoStatus
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory2::UnregisterStereoStatus (Xbox Series consoles)  
  
Unregisters a window or an event to stop it from receiving notification when stereo status changes.  
  
## Syntax  
  
```cpp
void UnregisterStereoStatus(  
         DWORD dwCookie  
)  
```  
  
### Parameters  
  
*dwCookie* &nbsp;&nbsp;\_In\_  
Type: DWORD  
  
A key value for the window or event to unregister. The [IDXGIFactory2::RegisterStereoStatusWindow](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIFactory/idxgifactory.md) or [IDXGIFactory2::RegisterStereoStatusEvent](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIFactory/idxgifactory.md) method returns this value.  
  
### Return value  
Type: void
  
None.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory2](./idxgifactory2_unregisterocclusionstatus.md)

  
  


