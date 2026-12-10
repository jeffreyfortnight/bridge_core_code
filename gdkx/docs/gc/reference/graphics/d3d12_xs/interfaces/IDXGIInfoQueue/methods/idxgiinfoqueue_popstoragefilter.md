---
author: sdgmiller
title: "PopStorageFilter (Xbox Series consoles)"
description: "Pops a storage filter from the top of the storage-filter stack."
kindex: IDXGIInfoQueue::PopStorageFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::PopStorageFilter (Xbox Series consoles)  
  
Pops a storage filter from the top of the storage-filter stack.  
  
## Syntax  
  
```cpp
void PopStorageFilter(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that pops the filter.  
  
### Return value  
Type: void
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

