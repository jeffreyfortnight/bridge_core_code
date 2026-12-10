---
author: sdgmiller
title: "SetMuteDebugOutput (Xbox Series consoles)"
description: "Turns the debug output on or off."
kindex: IDXGIInfoQueue::SetMuteDebugOutput
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::SetMuteDebugOutput (Xbox Series consoles)  
  
Turns the debug output on or off.  
  
## Syntax  
  
```cpp
void SetMuteDebugOutput(  
         DXGI_DEBUG_ID Producer,  
         BOOL bMute  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that sets the number.  
  
*bMute* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Specifies whether the debug output is turned on; **TRUE** to turn debug output on, otherwise, **FALSE**.   
  
### Return value  
Type: void
  
None.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

