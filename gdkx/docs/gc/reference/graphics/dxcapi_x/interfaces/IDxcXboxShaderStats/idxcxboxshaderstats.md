---
author: sdgmiller
title: "IDxcXboxShaderStats"
description: "(Deprecated) Interface used to query shader stats from precompiled shaders."
kindex: IDxcXboxShaderStats
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxShaderStats  

(Deprecated) Interface used to query shader stats from precompiled shaders. 

## Syntax  
  
```cpp  
class IDxcXboxShaderStats : public IUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [IDxcXboxShaderStats::GetShaderStats](./methods/idxcxboxshaderstats_getshaderstats.md) | (Deprecated) Retrieve the shader stats for a hardware shader stage. |  

  
## Remarks  
  
This interface is now deprecated. Please use `IDxcXboxHwShader::GetShaderStats` instead.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  
  


