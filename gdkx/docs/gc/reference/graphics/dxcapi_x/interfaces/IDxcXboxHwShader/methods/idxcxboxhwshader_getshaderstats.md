---
author: sdgmiller
title: "IDxcXboxHwShader::GetShaderStats"
description: "Retrieve the shader stats for the hardware shader stage."
kindex: IDxcXboxHwShader::GetShaderStats
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxHwShader::GetShaderStats  

Retrieve the shader stats for the hardware shader stage.

## Syntax  
  
```cpp
HRESULT GetShaderStats(  
         DxcXboxShaderStatsClass StatsClass,  
         uint32_t Flag,  
         IDxcBlob **ppResult  
)  
```  
  
### Parameters  
  
*StatsClass* &nbsp;&nbsp;\_In\_  
Type: [DxcXboxShaderStatsClass](../../../enums/dxcxboxshaderstatsclass.md)  
  
One of the enum values of `DxcXboxShaderStatsClass`. Specifies which version of shader stats struct `IDxcBlob` is going to be.
  
*Flag* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
Reserved.
  
***ppResult* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: IDxcBlob  
  
Returns a binary blob containing a `DxcXboxShaderStaticsV1` struct or a struct that inherits from it, depending on `StatsClass` passed in.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
`DxcXboxShaderStatsClass::V2` only has support on Xbox One for `DxcXboxShaderStatsV2::RawInstStats`. The unsupported members of `DxcXboxShaderStaticsV2` will be set to 0.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxHwShader](./idxcxboxhwshader_getcode.md)

  
  

