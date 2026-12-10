---
author: sdgmiller
title: "RegisterStereoStatusEvent (Xbox Series consoles)"
description: "Registers to receive notification of changes in stereo status by using event signaling."
kindex: IDXGIFactory2::RegisterStereoStatusEvent
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory2::RegisterStereoStatusEvent (Xbox Series consoles)  
  
Registers to receive notification of changes in stereo status by using event signaling.  
  
## Syntax  
  
```cpp
HRESULT RegisterStereoStatusEvent(  
         HANDLE hEvent,  
         DWORD* pdwCookie  
)  
```  
  
### Parameters  
  
*hEvent* &nbsp;&nbsp;\_In\_  
Type: HANDLE  
  
A handle to the event object that the operating system sets when notification of stereo status change occurs.  
  
*pdwCookie* &nbsp;&nbsp;\_Out\_  
Type: DWORD\*  
  
A pointer to a key value that an application can pass to the [IDXGIFactory2::UnregisterStereoStatus](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIFactory/idxgifactory.md) method to unregister the notification event that *hEvent* specifies.   
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory2](./idxgifactory2_unregisterocclusionstatus.md)

  
  


