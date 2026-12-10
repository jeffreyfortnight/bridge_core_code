---
author: sdgmiller
title: "GetParent (Xbox Series consoles)"
description: "Gets the parent of the object."
kindex: IDXGIObject::GetParent
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIObject::GetParent (Xbox Series consoles)  
  
Gets the parent of the object.  
  
## Syntax  
  
```cpp
HRESULT GetParent(  
         REFIID riid,  
         void** ppParent  
)  
```  
  
### Parameters  
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
The identifier of the requested interface.  
  
*ppParent* &nbsp;&nbsp;\_Out\_  
Type: void\*\*  
  
The address of a pointer to the parent object.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIObject](./idxgiobject_getprivatedata.md)

  
  

