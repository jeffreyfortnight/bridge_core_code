---
author: sdgmiller
title: "GetBreakOnSeverity (Xbox Series consoles)"
description: "Determines whether the break on a message severity level is turned on or off."
kindex: IDXGIInfoQueue::GetBreakOnSeverity
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetBreakOnSeverity (Xbox Series consoles)  
  
Determines whether the break on a message severity level is turned on or off.  
  
## Syntax  
  
```cpp
BOOL GetBreakOnSeverity(  
         DXGI_DEBUG_ID Producer,  
         DXGI_INFO_QUEUE_MESSAGE_SEVERITY Severity  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the breaking status.  
  
*Severity* &nbsp;&nbsp;\_In\_  
Type: [DXGI_INFO_QUEUE_MESSAGE_SEVERITY](https://learn.microsoft.com/windows/desktop/api/dxgidebug/ne-dxgidebug-dxgi_info_queue_message_severity)  
  
The severity of the message.  
  
### Return value  
Type: BOOL
  
Returns **TRUE** if the break on the specified message severity is turned on; otherwise, **FALSE**.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

