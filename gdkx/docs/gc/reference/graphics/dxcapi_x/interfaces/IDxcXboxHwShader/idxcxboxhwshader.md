---
author: sdgmiller
title: "IDxcXboxHwShader"
description: "Interface used to query data from a precompiled hardware shader stage."
kindex: IDxcXboxHwShader
ms.author: hanbyang
ms.topic: reference
edited: 05/15/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxHwShader  

Interface used to query data from a precompiled hardware shader stage.

## Syntax  
  
```cpp  
class IDxcXboxHwShader : public IUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetCode](./methods/idxcxboxhwshader_getcode.md) | Retrieve the encoded hardware shader instructions for this shader stage. |  
| [GetDebugInfo](./methods/idxcxboxhwshader_getdebuginfo.md) | Retrieve the hardware specific debug info for the shader stage. |  
| [IDxcXboxHwShader::GetShaderStats](./methods/idxcxboxhwshader_getshaderstats.md) | Retrieve the shader stats for the hardware shader stage. |  
| [GetStageName](./methods/idxcxboxhwshader_getstagename.md) | Retrieve the hardware shader stage name as a string. |  

  
## Remarks  
  
This interface represents a hardware shader stage of a precompile DXIL or PDB. It's created by calling `IDxcXboxContainer::GetShader`.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  
  


