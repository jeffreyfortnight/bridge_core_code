---
author: sdgmiller
title: "GetCode"
description: "Retrieve the encoded hardware shader instructions for this shader stage."
kindex: IDxcXboxHwShader::GetCode
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxHwShader::GetCode  

Retrieve the encoded hardware shader instructions for this shader stage.

## Syntax  
  
```cpp
HRESULT GetCode(  
         IDxcBlob **ppResult  
)  
```  
  
### Parameters  
  
***ppResult* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: IDxcBlob  
  
The binary blob containing the shader instructions.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
The returned shader instruction blob contains the instructions only and no extra data.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxHwShader](./idxcxboxhwshader_getcode.md)

  
  

