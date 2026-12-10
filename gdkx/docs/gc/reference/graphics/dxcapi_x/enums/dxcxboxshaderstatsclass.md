---
author: sdgmiller
title: "DxcXboxShaderStatsClass"
description: "Version number of the DxcXboxShaderStatistics* structure queried from `IDxcXboxShaderStats::GetShaderStats`."
kindex: DxcXboxShaderStatsClass
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# DxcXboxShaderStatsClass  

Version number of the DxcXboxShaderStatistics* structure queried from `IDxcXboxShaderStats::GetShaderStats`.

## Syntax  
  
```cpp
enum class DxcXboxShaderStatsClass    
{  
    V1 = 1,  
    V2 = 2
}  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| V1 | Corresponds to `DxcXboxShaderStaticsV1` |  
| V2 | Corresponds to `DxcXboxShaderStaticsV2` |  
  
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  

