---
author: sdgmiller
title: "PushCopyOfStorageFilter (Xbox Series consoles)"
description: "Pushes a copy of the storage filter that is currently on the top of the storage-filter stack onto the storage-filter stack."
kindex: IDXGIInfoQueue::PushCopyOfStorageFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::PushCopyOfStorageFilter (Xbox Series consoles)  
  
Pushes a copy of the storage filter that is currently on the top of the storage-filter stack onto the storage-filter stack.  
  
## Syntax  
  
```cpp
HRESULT PushCopyOfStorageFilter(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that pushes the copy of the storage filter.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

