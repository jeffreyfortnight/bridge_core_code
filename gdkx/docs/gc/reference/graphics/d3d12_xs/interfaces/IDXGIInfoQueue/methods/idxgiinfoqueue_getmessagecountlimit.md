---
author: sdgmiller
title: "GetMessageCountLimit (Xbox Series consoles)"
description: "Gets the maximum number of messages that can be added to the message queue."
kindex: IDXGIInfoQueue::GetMessageCountLimit
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetMessageCountLimit (Xbox Series consoles)  
  
Gets the maximum number of messages that can be added to the message queue.  
  
## Syntax  
  
```cpp
UINT64 GetMessageCountLimit(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the number.  
  
### Return value  
Type: UINT64
  
Returns the maximum number of messages that can be added to the queue. -1 means no limit.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

