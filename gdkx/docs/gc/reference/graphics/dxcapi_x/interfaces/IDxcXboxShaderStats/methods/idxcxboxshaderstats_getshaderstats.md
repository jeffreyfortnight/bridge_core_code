---
author: sdgmiller
title: "IDxcXboxShaderStats::GetShaderStats"
description: "(Deprecated) Retrieve the shader stats for a hardware shader stage."
kindex: IDxcXboxShaderStats::GetShaderStats
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxShaderStats::GetShaderStats  

(Deprecated) Retrieve the shader stats for a hardware shader stage.

## Syntax  
  
```cpp
HRESULT GetShaderStats(  
         const DxcBuffer *pContainer,  
         DxcXboxShaderStatsClass StatsClass,  
         uint32_t hwStage,  
         uint32_t Flag,  
         IDxcBlob **ppResult  
)  
```  
  
### Parameters  
  
**pContainer* &nbsp;&nbsp;\_In\_  
Type: DxcBuffer  
  
A precompiled DXIL shader.
  
*StatsClass* &nbsp;&nbsp;\_In\_  
Type: [DxcXboxShaderStatsClass](../../../enums/dxcxboxshaderstatsclass.md)  
  
One of the enum values of `DxcXboxShaderStatsClass`. Specifies which version of shader stats struct `IDxcBlob` is going to be.
  
*hwStage* &nbsp;&nbsp;\_In\_  
Type: uint32_t  
  
The hardware shader stage.
  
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
  
This interface is now deprecated. Please use `IDxcXboxHwShader::GetShaderStats` instead.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxShaderStats](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxShaderStats/idxcxboxshaderstats.md)

  
  

