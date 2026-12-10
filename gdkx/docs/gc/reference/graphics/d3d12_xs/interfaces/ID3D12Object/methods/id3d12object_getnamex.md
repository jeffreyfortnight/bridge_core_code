---
author: sdgmiller
title: "GetNameX (Xbox Series consoles)"
description: "Returns the name of this object, if any, that was provided earlier to ID3D12Object::SetName."
kindex: ID3D12Object::GetNameX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Object::GetNameX (Xbox Series consoles)  

Returns the name of this object, if any, that was provided earlier to ID3D12Object::SetName.

## Syntax  
  
```cpp
HRESULT GetNameX(  
         LPWSTR pName,  
         UINT* pNameLength  
)  
```  
  
### Parameters  
  
*pName* &nbsp;&nbsp;\_Out\_writes\_opt\_(*pNameLength)  
Type: LPWSTR  
  
The output string buffer to hold the name.    
  
*pNameLength* &nbsp;&nbsp;\_Inout\_opt\_  
Type: UINT*  
  
The length of the output string buffer, in characters.
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
This API is not functional when using the retail graphics driver; it only works with the instrumented and validated drivers.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Object](./id3d12object_setprivatedata_public.md)

  
  

