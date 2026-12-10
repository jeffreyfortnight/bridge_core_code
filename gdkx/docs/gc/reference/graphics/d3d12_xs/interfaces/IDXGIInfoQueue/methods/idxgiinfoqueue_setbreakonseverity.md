---
author: sdgmiller
title: "SetBreakOnSeverity (Xbox Series consoles)"
description: "Sets a message severity level to break on when a message with that severity level passes through the storage filter."
kindex: IDXGIInfoQueue::SetBreakOnSeverity
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::SetBreakOnSeverity (Xbox Series consoles)  
  
Sets a message severity level to break on when a message with that severity level passes through the storage filter.  
  
## Syntax  
  
```cpp
HRESULT SetBreakOnSeverity(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_MESSAGE_SEVERITY Severity,  
         BOOL bEnable  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that sets the breaking status.  
  
*Severity* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_MESSAGE_SEVERITY](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ne-dxgidebug-dxgi_info_queue_message_severity)  
  
The severity of the message.  
  
*bEnable* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Specifies whether the break on the specified message severity is enabled; **TRUE** to enable, **FALSE** to disable.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

