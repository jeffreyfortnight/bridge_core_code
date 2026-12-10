---
author: sdgmiller
title: "SetMessageCountLimit (Xbox Series consoles)"
description: "Sets the maximum number of messages that can be added to the message queue."
kindex: IDXGIInfoQueue::SetMessageCountLimit
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::SetMessageCountLimit (Xbox Series consoles)  
  
Sets the maximum number of messages that can be added to the message queue.  
  
## Syntax  
  
```cpp
HRESULT SetMessageCountLimit(  
         DXGI_DEBUG_ID Producer,  
         UINT64 MessageCountLimit  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that sets the number.  
  
*MessageCountLimit* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
Specifies the maximum number of messages that can be added to the queue. -1 means no limit.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

