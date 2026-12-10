---
author: sdgmiller
title: "AddRetrievalFilterEntries (Xbox Series consoles)"
description: "Adds retrieval filters to the top of the retrieval-filter stack."
kindex: IDXGIInfoQueue::AddRetrievalFilterEntries
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::AddRetrievalFilterEntries (Xbox Series consoles)  
  
Adds retrieval filters to the top of the retrieval-filter stack.  
  
## Syntax  
  
```cpp
HRESULT AddRetrievalFilterEntries(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_FILTER* pFilter  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that produced the filters.  
  
*pFilter* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_FILTER](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ns-dxgidebug-dxgi_info_queue_filter)\*  
  
An array of `DXGI_INFO_QUEUE_FILTER` structures that describe the filters.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

