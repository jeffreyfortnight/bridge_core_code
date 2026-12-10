---
author: sdgmiller
title: "GetNumShaders"
description: "Query the number of hardware shaders in the precompiled DXIL."
kindex: IDxcXboxContainer::GetNumShaders
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxContainer::GetNumShaders  

Query the number of hardware shaders in the precompiled DXIL.

## Syntax  
  
```cpp
HRESULT GetNumShaders(  
         UINT32 *pNumber  
)  
```  
  
### Parameters  
  
**pNumber* &nbsp;&nbsp;\_Out\_  
Type: UINT32  
  
Returns the number of hardware shaders.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
There may be multiple hardware shaders in a precompiled DXIL.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxContainer](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxContainer/idxcxboxcontainer.md)

  
  

