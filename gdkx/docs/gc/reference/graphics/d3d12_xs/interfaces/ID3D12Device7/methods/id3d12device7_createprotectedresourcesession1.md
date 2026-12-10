---
author: sdgmiller
title: "CreateProtectedResourceSession1 (Xbox Series consoles)"
description: "Not supported on Xbox."
kindex: ID3D12Device7::CreateProtectedResourceSession1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device7::CreateProtectedResourceSession1 (Xbox Series consoles)  
  
Not supported on Xbox.  
  
## Syntax  
  
```cpp
HRESULT CreateProtectedResourceSession1(  
         const D3D12_PROTECTED_RESOURCE_SESSION_DESC1* pDesc,  
         REFIID riid,  
         void** ppSession  
)  
```  
  
### Parameters  
  
*pDesc* &nbsp;&nbsp;\_In\_  
Type: [D3D12_PROTECTED_RESOURCE_SESSION_DESC1*](../../../structs/d3d12_protected_resource_session_desc1.md)  
  
Not supported on Xbox.  
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
Not supported on Xbox.  
  
*ppSession* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: void**  
  
Not supported on Xbox.  
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device7](./id3d12device7_createprotectedresourcesession1.md)

  
  

