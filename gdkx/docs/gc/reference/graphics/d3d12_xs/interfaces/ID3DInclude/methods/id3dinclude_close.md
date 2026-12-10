---
author: sdgmiller
title: "ID3DInclude::Close (Xbox Series consoles)"
description: "A user-implemented method for closing a shader #include file."
kindex: ID3DInclude::Close
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DInclude::Close (Xbox Series consoles)  

A user-implemented method for closing a shader #include file.    

## Syntax  
  
```cpp
HRESULT Close(  
         LPCVOID pData  
)  
```  
  
### Parameters  
  
*pData* &nbsp;&nbsp;  
Type: LPCVOID  
  
Pointer to the buffer that contains the include directives. This is the pointer that was returned by the corresponding [ID3DInclude::Open](./id3dinclude_open.md) call.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3DInclude](./id3dinclude_close.md)

  
  

