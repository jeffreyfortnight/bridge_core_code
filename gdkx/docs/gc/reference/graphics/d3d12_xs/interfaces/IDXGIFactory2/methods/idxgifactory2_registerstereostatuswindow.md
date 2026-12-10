---
author: sdgmiller
title: "RegisterStereoStatusWindow (Xbox Series consoles)"
description: "Registers an application window to receive notification messages of changes of stereo status."
kindex: IDXGIFactory2::RegisterStereoStatusWindow
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory2::RegisterStereoStatusWindow (Xbox Series consoles)  
  
Registers an application window to receive notification messages of changes of stereo status.  
  
## Syntax  
  
```cpp
HRESULT RegisterStereoStatusWindow(  
         HWND WindowHandle,  
         UINT wMsg,  
         DWORD* pdwCookie  
)  
```  
  
### Parameters  
  
*WindowHandle* &nbsp;&nbsp;\_In\_  
Type: HWND  
  
The handle of the window to send a notification message to when stereo status change occurs.  
  
*wMsg* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The identifier of the notification message to send.  
  
*pdwCookie* &nbsp;&nbsp;\_Out\_  
Type: DWORD\*  
  
A pointer to a key value that an application can pass to the [IDXGIFactory2::UnregisterStereoStatus](../gc\reference\graphics\d3d12_xs\interfaces\IDXGIFactory/idxgifactory.md) method to unregister the notification message that *wMsg* specifies.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory2](./idxgifactory2_unregisterocclusionstatus.md)

  
  


