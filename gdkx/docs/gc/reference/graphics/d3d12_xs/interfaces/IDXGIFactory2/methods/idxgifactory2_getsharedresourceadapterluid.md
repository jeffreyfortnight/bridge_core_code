---
author: sdgmiller
title: "GetSharedResourceAdapterLuid (Xbox Series consoles)"
description: "Identifies the adapter on which a shared resource object was created."
kindex: IDXGIFactory2::GetSharedResourceAdapterLuid
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIFactory2::GetSharedResourceAdapterLuid (Xbox Series consoles)  
  
Identifies the adapter on which a shared resource object was created.  
  
## Syntax  
  
```cpp
HRESULT GetSharedResourceAdapterLuid(  
         HANDLE hResource,  
         LUID* pLuid  
)  
```  
  
### Parameters  
  
*hResource* &nbsp;&nbsp;\_In\_  
Type: HANDLE  
  
A handle to a shared resource object.  
  
*pLuid* &nbsp;&nbsp;\_Out\_  
Type: LUID\*  
  
A pointer to a variable that receives a locally unique identifier (LUID) value that identifies the adapter. An LUID is a 64-bit value that is guaranteed to be unique only on the operating system on which it was generated. The uniqueness of an LUID is guaranteed only until the operating system is restarted.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIFactory2](./idxgifactory2_unregisterocclusionstatus.md)

  
  

