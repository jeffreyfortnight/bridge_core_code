---
author: sdgmiller
title: "MakeWindowAssociation (Xbox Series consoles)"
description: "Allows DXGI to monitor an application's message queue for the **Alt+Enter** key sequence (which causes the application to switch from windowed to full screen or vice versa)."
kindex: IDXGIFactory::MakeWindowAssociation
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory::MakeWindowAssociation (Xbox Series consoles)  
  
Allows DXGI to monitor an application's message queue for the **Alt+Enter** key sequence (which causes the application to switch from windowed to full screen or vice versa).  
  
## Syntax  
  
```cpp
HRESULT MakeWindowAssociation(  
         HWND WindowHandle,  
         UINT Flags  
)  
```  
  
### Parameters  
  
*WindowHandle* &nbsp;&nbsp;  
Type: HWND  
  
The handle of the window that is to be monitored. This parameter can be **NULL**, but only if *Flags* is also 0.  
  
*Flags* &nbsp;&nbsp;  
Type: UINT  
  
One or more of the following values.  
  | Value | Description |
  | ----- | ----------- |
  | DXGI_MWA_NO_WINDOW_CHANGES | Prevent DXGI from monitoring an applications message queue; this makes DXGI unable to respond to mode changes. |  
  | DXGI_MWA_NO_ALT_ENTER | Prevent DXGI from responding to an **Alt+Enter** sequence. |  
  | DXGI_MWA_NO_PRINT_SCREEN | Prevent DXGI from responding to a **Print Screen** key. |  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory](./idxgifactory_createsoftwareadapter.md)

  
  

