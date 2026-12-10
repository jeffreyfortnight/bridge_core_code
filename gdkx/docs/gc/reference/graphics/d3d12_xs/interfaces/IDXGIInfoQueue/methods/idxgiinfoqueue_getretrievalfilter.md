---
author: sdgmiller
title: "GetRetrievalFilter (Xbox Series consoles)"
description: "Gets the retrieval filter at the top of the retrieval-filter stack."
kindex: IDXGIInfoQueue::GetRetrievalFilter
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetRetrievalFilter (Xbox Series consoles)  
  
Gets the retrieval filter at the top of the retrieval-filter stack.  
  
## Syntax  
  
```cpp
HRESULT GetRetrievalFilter(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_FILTER* pFilter,  
         SIZE_T* pFilterByteLength  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the filter.  
  
*pFilter* &nbsp;&nbsp;\_Out\_writes\_bytes\_opt\_(\*pFilterByteLength)  
Type: [DXGI_INFO_QUEUE_FILTER](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ns-dxgidebug-dxgi_info_queue_filter)\*  
  
A pointer to the `DXGI_INFO_QUEUE_FILTER` structure that describes the filter.  
  
*pFilterByteLength* &nbsp;&nbsp;\_Inout\_  
Type: SIZE_T\*  
  
A pointer to a variable that receives the size, in bytes, of the filter description to which *pFilter* points. If *pFilter* is NULL, `GetRetrievalFilter` outputs the size of the retrieval filter.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

