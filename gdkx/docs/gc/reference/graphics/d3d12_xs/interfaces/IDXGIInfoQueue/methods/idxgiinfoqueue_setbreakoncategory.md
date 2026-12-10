---
author: sdgmiller
title: "SetBreakOnCategory (Xbox Series consoles)"
description: "Sets a message category to break on when a message with that category passes through the storage filter."
kindex: IDXGIInfoQueue::SetBreakOnCategory
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::SetBreakOnCategory (Xbox Series consoles)  
  
Sets a message category to break on when a message with that category passes through the storage filter.  
  
## Syntax  
  
```cpp
HRESULT SetBreakOnCategory(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_MESSAGE_CATEGORY Category,  
         BOOL bEnable  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that sets the breaking status.  
  
*Category* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_MESSAGE_CATEGORY](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ne-dxgidebug-dxgi_info_queue_message_category)  
  
The category of the message.  
  
*bEnable* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Specifies whether the break on the specified message category is enabled; **TRUE** to enable, **FALSE** to disable.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

