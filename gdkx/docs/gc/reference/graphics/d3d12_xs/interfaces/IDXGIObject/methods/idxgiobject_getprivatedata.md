---
author: sdgmiller
title: "GetPrivateData (Xbox Series consoles)"
description: "Get a pointer to the object's data."
kindex: IDXGIObject::GetPrivateData
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIObject::GetPrivateData (Xbox Series consoles)  

Get a pointer to the object's data.  

## Syntax  
  
```cpp
HRESULT GetPrivateData(  
         REFGUID Name,  
         UINT* pDataSize,  
         void* pData  
)  
```  
  
### Parameters  
  
*Name* &nbsp;&nbsp;\_In\_  
Type: [REFGUID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/6e7d7108-c213-40bc-8294-ac13fe68fd50)  
  
A GUID that identifies the data.
  
*pDataSize* &nbsp;&nbsp;\_Inout\_  
Type: UINT\*  
  
The size of the data.  
  
*pData* &nbsp;&nbsp;\_Out\_writes\_bytes\_(\*pDataSize)  
Type: void\*  
  
A pointer to the data.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIObject](./idxgiobject_getprivatedata.md)

  
  

