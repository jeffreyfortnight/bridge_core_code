---
author: sdgmiller
title: "EnqueueSetEvent (Xbox Series consoles)"
description: "Flushes any outstanding rendering commands and sets the specified event object to the signaled state after all previously submitted rendering commands complete."
kindex: IDXGIDevice2::EnqueueSetEvent
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIDevice2::EnqueueSetEvent (Xbox Series consoles)  

Flushes any outstanding rendering commands and sets the specified event object to the signaled state after all previously submitted rendering commands complete.    

## Syntax  
  
```cpp
HRESULT EnqueueSetEvent(  
         HANDLE hEvent  
)  
```  
  
### Parameters  
  
*hEvent* &nbsp;&nbsp;\_In\_  
Type: HANDLE  
  
A handle to the event object. The [CreateEvent](https://learn.microsoft.com/windows/win32/api/synchapi/nf-synchapi-createeventa) or [OpenEvent](https://learn.microsoft.com/windows/win32/api/synchapi/nf-synchapi-openeventa) function returns this handle. All types of event objects (manual-reset, auto-reset, and so on) are supported.

The handle must have the EVENT_MODIFY_STATE access right.     
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIDevice2](./idxgidevice2_reclaimresources.md)

  
  

