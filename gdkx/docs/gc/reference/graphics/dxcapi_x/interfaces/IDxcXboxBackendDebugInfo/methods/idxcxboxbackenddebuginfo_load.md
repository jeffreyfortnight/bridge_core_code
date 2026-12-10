---
author: sdgmiller
title: "IDxcXboxBackendDebugInfo::Load"
description: "Load a precompiled DXIL or PDB into the interface."
kindex: IDxcXboxBackendDebugInfo::Load
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxBackendDebugInfo::Load  

Load a precompiled DXIL or PDB into the interface.

## Syntax  
  
```cpp
HRESULT Load(  
         IDxcBlob *pShaderBlob  
)  
```  
  
### Parameters  
  
**pShaderBlob* &nbsp;&nbsp;\_In\_  
Type: IDxcBlob  
  
An input blob that can either be a DXIL or PDB.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
This method must be called successfully before calling any of the other methods to query contents.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxBackendDebugInfo](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxBackendDebugInfo/idxcxboxbackenddebuginfo.md)

  
  

