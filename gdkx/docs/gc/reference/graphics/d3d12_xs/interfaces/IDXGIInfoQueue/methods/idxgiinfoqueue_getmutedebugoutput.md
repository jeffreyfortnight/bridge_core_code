---
author: sdgmiller
title: "GetMuteDebugOutput (Xbox Series consoles)"
description: "Determines whether the debug output is turned on or off."
kindex: IDXGIInfoQueue::GetMuteDebugOutput
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetMuteDebugOutput (Xbox Series consoles)  
  
Determines whether the debug output is turned on or off.  
  
## Syntax  
  
```cpp
BOOL GetMuteDebugOutput(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the number.  
  
### Return value  
Type: BOOL
  
Returns **TRUE** if the debug output is turned on; otherwise, **FALSE**.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

