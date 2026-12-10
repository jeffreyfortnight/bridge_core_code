---
author: sdgmiller
title: "GetStorageFilterStackSize (Xbox Series consoles)"
description: "Gets the size of the storage-filter stack in bytes."
kindex: IDXGIInfoQueue::GetStorageFilterStackSize
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIInfoQueue::GetStorageFilterStackSize (Xbox Series consoles)  
  
Gets the size of the storage-filter stack in bytes.  
  
## Syntax  
  
```cpp
UINT GetStorageFilterStackSize(  
         DXGI_DEBUG_ID Producer  
)  
```  
  
### Parameters  
  
*Producer* &nbsp;&nbsp;\_In\_  
Type: [DXGI_DEBUG_ID](https://learn.microsoft.com/windows/desktop/direct3ddxgi/dxgi-debug-id)  
  
The identifier of the entity that gets the size.    
  
### Return value  
Type: UINT
  
Returns the size of the storage-filter stack in bytes.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIInfoQueue](./idxgiinfoqueue_addmessage.md)

  
  

