---
author: sdgmiller
title: "IDxcXboxContainer::Load"
description: "Load a precompiled DXIL into the interface."
kindex: IDxcXboxContainer::Load
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxContainer::Load  

Load a precompiled DXIL into the interface.

## Syntax  
  
```cpp
HRESULT Load(  
         IDxcBlob *pContainerBlob,  
         IDxcBlob *pPDBBlob= nullptr  
)  
```  
  
### Parameters  
  
**pContainerBlob* &nbsp;&nbsp;\_In\_  
Type: IDxcBlob  
  
The DXIL container blob.
  
**pPDBBlob* &nbsp;&nbsp;\_In\_  
Type: IDxcBlob  
  
The PDB blob.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
If the PDB is given, the `IDxcXboxHwShader` can be used to query hardware debug info. Either the DXIL container or the PDB can be omitted.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxContainer](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxContainer/idxcxboxcontainer.md)

  
  

