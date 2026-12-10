---
author: sdgmiller
title: "ClearStoredMessages (Xbox Series consoles)"
description: "Clears all messages from the message queue."
kindex: IDXGIInfoQueue::ClearStoredMessages
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::ClearStoredMessages (Xbox Series consoles)  

Clears all messages from the message queue.  

## Syntax  
  
```cpp
void ClearStoredMessages(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that clears the messages.  
  
### Return value  
Type: void
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

