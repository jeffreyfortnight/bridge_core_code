---
author: sdgmiller
title: "XGInitializeLibrary (Xbox Series consoles)"
description: "Performs one-time allocation and initialization of global state within XG_XS."
kindex: XGInitializeLibrary
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XGInitializeLibrary (Xbox Series consoles)  

Performs one-time allocation and initialization of global state within XG_XS.  

## Syntax  
  
```cpp
HRESULT XGInitializeLibrary(  
)  
```  
  
### Parameters  
  
  
### Return value
Type: HRESULT
  
Returns S_OK on success. If XG_XS is already initialized, XGInitializeLibrary will return S_FALSE.   
  
## Remarks  
  
XGInitializeLibrary is safe to call multiple times; if XG_XS is already initialized, XGInitializeLibrary will return S_FALSE instead of S_OK.
XGInitializeLibrary is not thread safe; please ensure it is not called at the same time as any other XG API.
A call to XGInitializeLibrary is optional - all texture computer creation methods, as well as XGSetHardwareVersion, contain an implicit call to XGInitializeLibrary.    
  
  
## Requirements  
  
**Header:** xg_xs.h  
  
**Library:** xg_xs.lib  
  
**Supported Platforms**: Xbox Series X&#124;S  
  
## See also  
[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

