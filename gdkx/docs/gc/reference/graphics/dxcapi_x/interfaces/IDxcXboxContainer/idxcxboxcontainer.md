---
author: sdgmiller
title: "IDxcXboxContainer"
description: "Interface used to query hardware shaders from DXIL containers."
kindex: IDxcXboxContainer
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxContainer  

Interface used to query hardware shaders from DXIL containers.

## Syntax  
  
```cpp  
class IDxcXboxContainer : public IUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetNumShaders](./methods/idxcxboxcontainer_getnumshaders.md) | Query the number of hardware shaders in the precompiled DXIL. |  
| [GetShader](./methods/idxcxboxcontainer_getshader.md) | Retrieves the hardware shader at the specified index. |  
| [IDxcXboxContainer::Load](./methods/idxcxboxcontainer_load.md) | Load a precompiled DXIL into the interface. |  

  
## Remarks  
  
A precompile DXIL contains hardware shaders. This interface can be used to query hardware shaders from DXIL containers.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  
  


