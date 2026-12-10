---
author: sdgmiller
title: "SetPrivateDataInterface (Xbox Series consoles)"
description: "Set an interface in the object's private data."
kindex: IDXGIObject::SetPrivateDataInterface
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIObject::SetPrivateDataInterface (Xbox Series consoles)  
  
Set an interface in the object's private data.  
  
## Syntax  
  
```cpp
HRESULT SetPrivateDataInterface(  
         REFGUID Name,  
         const IUnknown* pUnknown  
)  
```  
  
### Parameters  
  
*Name* &nbsp;&nbsp;\_In\_  
Type: [REFGUID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/6e7d7108-c213-40bc-8294-ac13fe68fd50)  
  
A GUID that identifies the interface.  
  
*pUnknown* &nbsp;&nbsp;\_In\_  
Type: [IUnknown](https://learn.microsoft.com/windows/desktop/api/unknwn/nn-unknwn-iunknown)\*  
  
The interface to set.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIObject](./idxgiobject_getprivatedata.md)

  
  

