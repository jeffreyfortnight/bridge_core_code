---
author: sdgmiller
title: "AddToStateObject (Xbox Series consoles)"
description: "Incrementally add to an existing state object."
kindex: ID3D12Device7::AddToStateObject
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device7::AddToStateObject (Xbox Series consoles)  
  
Incrementally add to an existing state object. This incurs lower CPU overhead than creating a state object from scratch that is a superset of an existing one (for example, adding a few more shaders).  
  
## Syntax  
  
```cpp
HRESULT AddToStateObject(  
         const D3D12_STATE_OBJECT_DESC* pAddition,  
         ID3D12StateObject* pStateObjectToGrowFrom,  
         REFIID riid,  
         void** ppNewStateObject  
)  
```  
  
### Parameters  
  
*pAddition* &nbsp;&nbsp;\_In\_  
Type: D3D12_STATE_OBJECT_DESC*  
  
Description of state object contents to add to existing state object.  
  
*pStateObjectToGrowFrom* &nbsp;&nbsp;\_In\_  
Type: ID3D12StateObject*  
  
Existing state object, which can be in use (for example, active raytracing) during this operation.  
  
*riid* &nbsp;&nbsp;\_In\_  
Type: REFIID  
  
Must be the IID of the `ID3D12StateObject` interface.  
  
*ppNewStateObject* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: void**  
  
Returned state object.  
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device7](./id3d12device7_createprotectedresourcesession1.md)

  
  

