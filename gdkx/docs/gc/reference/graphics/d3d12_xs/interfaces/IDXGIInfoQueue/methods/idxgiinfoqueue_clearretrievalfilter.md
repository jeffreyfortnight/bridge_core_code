---
author: sdgmiller
title: "ClearRetrievalFilter (Xbox Series consoles)"
description: "Removes a retrieval filter from the top of the retrieval-filter stack."
kindex: IDXGIInfoQueue::ClearRetrievalFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::ClearRetrievalFilter (Xbox Series consoles)  
  
Removes a retrieval filter from the top of the retrieval-filter stack.  
  
## Syntax  
  
```cpp
void ClearRetrievalFilter(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that removes the filters.  
  
### Return value  
Type: void
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

