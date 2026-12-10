---
author: sdgmiller
title: "AddMessage (Xbox Series consoles)"
description: "Adds a debug message to the message queue and sends that message to the debug output."
kindex: IDXGIInfoQueue::AddMessage
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::AddMessage (Xbox Series consoles)  
  
Adds a debug message to the message queue and sends that message to the debug output.  
  
## Syntax  
  
```cpp
HRESULT AddMessage(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_MESSAGE_CATEGORY Category,  
         DXGI_INFO_QUEUE_MESSAGE_SEVERITY Severity,  
         DXGI_INFO_QUEUE_MESSAGE_ID ID,  
         LPCSTR pDescription  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that produced the message.  
  
*Category* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_MESSAGE_CATEGORY](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ne-dxgidebug-dxgi_info_queue_message_category)  
  
The category of the message.  
  
*Severity* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_MESSAGE_SEVERITY](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ne-dxgidebug-dxgi_info_queue_message_severity)  
  
The severity of the message.  
  
*ID* &nbsp;&nbsp;\_In\_  
Type: DXGI_INFO_QUEUE_MESSAGE_ID  
  
The unique identifier of the message.  
  
*pDescription* &nbsp;&nbsp;\_In\_  
Type: LPCSTR  
  
The message string.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

