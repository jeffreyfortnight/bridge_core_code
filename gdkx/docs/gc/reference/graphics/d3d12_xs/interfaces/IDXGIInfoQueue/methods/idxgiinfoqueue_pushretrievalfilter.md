---
author: sdgmiller
title: "PushRetrievalFilter (Xbox Series consoles)"
description: "Pushes a retrieval filter onto the retrieval-filter stack."
kindex: IDXGIInfoQueue::PushRetrievalFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::PushRetrievalFilter (Xbox Series consoles)  
  
Pushes a retrieval filter onto the retrieval-filter stack.  
  
## Syntax  
  
```cpp
HRESULT PushRetrievalFilter(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_FILTER* pFilter  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: DXGI_DEBUG_ID  
  
A `DXGI_DEBUG_ID` value that identifies the entity that pushes the filter.  
  
*pFilter* &nbsp;&nbsp;\_In\_  
Type: DXGI_INFO_QUEUE_FILTER\*  
  
A pointer to a `DXGI_INFO_QUEUE_FILTER` structure that describes the filter.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

