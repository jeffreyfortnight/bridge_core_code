---
author: sdgmiller
title: "PushDenyAllRetrievalFilter (Xbox Series consoles)"
description: "Pushes a deny-all retrieval filter onto the retrieval-filter stack."
kindex: IDXGIInfoQueue::PushDenyAllRetrievalFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::PushDenyAllRetrievalFilter (Xbox Series consoles)  
  
Pushes a deny-all retrieval filter onto the retrieval-filter stack.  
  
## Syntax  
  
```cpp
HRESULT PushDenyAllRetrievalFilter(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that pushes the deny-all retrieval filter.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

