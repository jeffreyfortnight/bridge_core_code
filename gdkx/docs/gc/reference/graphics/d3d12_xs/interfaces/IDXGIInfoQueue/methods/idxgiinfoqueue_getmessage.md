---
author: sdgmiller
title: "GetMessage (Xbox Series consoles)"
description: "Gets a message from the message queue."
kindex: IDXGIInfoQueue::GetMessage
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetMessage (Xbox Series consoles)  
  
Gets a message from the message queue.  
  
## Syntax  
  
```cpp
HRESULT GetMessage(  
         DXGI_DEBUG_ID Producer,  
         UINT64 MessageIndex,  
         DXGI_INFO_QUEUE_MESSAGE* pMessage,  
         SIZE_T* pMessageByteLength  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the message.  
  
*MessageIndex* &nbsp;&nbsp;\_In\_  
Type: UINT64  
  
An index into the message queue after an optional retrieval filter has been applied. This can be between 0 and the number of messages in the message queue that pass through the retrieval filter. Call [IDXGIInfoQueue::GetNumStoredMessagesAllowedByRetrievalFilters](./idxgiinfoqueue_getnumstoredmessagesallowedbyretrievalfilters.md) to obtain this number. 0 is the message at the beginning of the message queue.  
  
*pMessage* &nbsp;&nbsp;\_Out\_writes\_bytes\_opt\_(\*pMessageByteLength)  
Type: [DXGI_INFO_QUEUE_MESSAGE](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ns-dxgidebug-dxgi_info_queue_message)*  
  
A pointer to a `DXGI_INFO_QUEUE_MESSAGE` structure that describes the message.  
  
*pMessageByteLength* &nbsp;&nbsp;\_Inout\_  
Type: SIZE_T\*  
  
A pointer to a variable that receives the size, in bytes, of the message description that *pMessage* points to. This size includes the size of the `DXGI_INFO_QUEUE_MESSAGE` structure in bytes.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

