---
author: sdgmiller
title: "GetWindowAssociation (Xbox Series consoles)"
description: "Get the window through which the user controls the transition to and from full screen."
kindex: IDXGIFactory::GetWindowAssociation
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory::GetWindowAssociation (Xbox Series consoles)  
  
Get the window through which the user controls the transition to and from full screen.  
  
## Syntax  
  
```cpp
HRESULT GetWindowAssociation(  
         HWND* pWindowHandle  
)  
```  
  
### Parameters  
  
*pWindowHandle* &nbsp;&nbsp;\_Out\_  
Type: HWND\*  
  
A pointer to a window handle.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory](./idxgifactory_createsoftwareadapter.md)

  
  

