---
author: sdgmiller
title: "GetNumMessagesDeniedByStorageFilter (Xbox Series consoles)"
description: "Gets the number of messages that were denied passage through a storage filter."
kindex: IDXGIInfoQueue::GetNumMessagesDeniedByStorageFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetNumMessagesDeniedByStorageFilter (Xbox Series consoles)  
  
Gets the number of messages that were denied passage through a storage filter.  
  
## Syntax  
  
```cpp
UINT64 GetNumMessagesDeniedByStorageFilter(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the number.  
  
### Return value  
Type: UINT64
  
Returns the number of messages denied by a storage filter.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

