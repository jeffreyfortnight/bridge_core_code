---
author: sdgmiller
title: "XGTerminateLibrary (Xbox Series consoles)"
description: "Deallocates global state within XG_XS."
kindex: XGTerminateLibrary
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGTerminateLibrary (Xbox Series consoles)  

Deallocates global state within XG_XS.

## Syntax  
  
```cpp
HRESULT XGTerminateLibrary(  
)  
```  
  
### Parameters  
  
  
### Return value
Type: HRESULT
  
Returns S_OK on success. If XG_XS is already terminated, XGTerminateLibrary will return S_FALSE.  
  
## Remarks  
  
XGTerminateLibrary is safe to call multiple times; if XG_XS is already terminated, XGTerminateLibrary will return S_FALSE instead of S_OK.
XGTerminateLibrary is not thread safe; please ensure it is not called at the same time as any other XG API.
Following a call to XGTerminateLibrary, XG_XS can be reinitialized via a call to XGInitializeLibrary or implicitly via other XG APIs.    
  
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

