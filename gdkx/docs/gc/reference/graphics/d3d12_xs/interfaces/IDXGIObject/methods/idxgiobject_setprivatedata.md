---
author: sdgmiller
title: "SetPrivateData (Xbox Series consoles)"
description: "Sets application-defined data to the object and associates that data with a GUID."
kindex: IDXGIObject::SetPrivateData
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDXGIObject::SetPrivateData (Xbox Series consoles)  
  
Sets application-defined data to the object and associates that data with a GUID.  
  
## Syntax  
  
```cpp
HRESULT SetPrivateData(  
         REFGUID Name,  
         UINT DataSize,  
         const void* pData  
)  
```  
  
### Parameters  
  
*Name* &nbsp;&nbsp;\_In\_  
Type: [REFGUID](https://learn.microsoft.com/openspecs/windows_protocols/ms-oaut/6e7d7108-c213-40bc-8294-ac13fe68fd50)  
  
A GUID that identifies the data. Use this GUID in a call to [GetPrivateData](./idxgiobject_getprivatedata.md) to get the data.  
  
*DataSize* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The size of the object's data.  
  
*pData* &nbsp;&nbsp;\_In\_reads\_bytes\_(DataSize)  
Type: void*  
  
A pointer to the object's data.  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[IDXGIObject](./idxgiobject_getprivatedata.md)

  
  

