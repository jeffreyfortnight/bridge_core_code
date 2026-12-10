---
author: sdgmiller
title: "Open (Xbox Series consoles)"
description: "A user-implemented method for opening and reading the contents of a shader."
kindex: ID3DInclude::Open
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3DInclude::Open (Xbox Series consoles)  

A user-implemented method for opening and reading the contents of a shader.    

## Syntax  
  
```cpp
HRESULT Open(  
         D3D_INCLUDE_TYPE IncludeType,  
         LPCSTR pFileName,  
         LPCVOID pParentData,  
         LPCVOID *ppData,  
         UINT *pBytes  
)  
```  
  
### Parameters  
  
*IncludeType* &nbsp;&nbsp;  
Type: D3D_INCLUDE_TYPE  
  
A D3D_INCLUDE_TYPE-typed value that indicates the location of the #include file.    
  
*pFileName* &nbsp;&nbsp;  
Type: LPCSTR  
  
Name of the #include file.    
  
*pParentData* &nbsp;&nbsp;  
Type: LPCVOID  
  
Pointer to the container that includes the #include file. The compiler might pass NULL in pParentData.    
  
**ppData* &nbsp;&nbsp;  
Type: LPCVOID  
  
Pointer to the buffer that contains the include directives. This pointer remains valid until you callID3DInclude::Close.    
  
**pBytes* &nbsp;&nbsp;  
Type: UINT  
  
Pointer to the number of bytes that Open returns in ppData.    
  
  
### Return value  
Type: HRESULT
  
Returns S_OK if successful; otherwise, returns an error code. For a list of error codes, see [Direct3D 12 return codes](https://learn.microsoft.com/windows/win32/direct3d12/d3d12-graphics-reference-returnvalues).    
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3DInclude](./id3dinclude_close.md)

  
  

