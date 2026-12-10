---
author: sdgmiller
title: "GetDebugInfo"
description: "Retrieve the hardware specific debug info for the shader stage."
kindex: IDxcXboxHwShader::GetDebugInfo
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxHwShader::GetDebugInfo  

Retrieve the hardware specific debug info for the shader stage.

## Syntax  
  
```cpp
HRESULT GetDebugInfo(  
         IDxcBlob **ppResult  
)  
```  
  
### Parameters  
  
***ppResult* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: IDxcBlob  
  
The binary blob containing the debug info.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
This method is intended for internal and tool use only.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxHwShader](./idxcxboxhwshader_getcode.md)

  
  

