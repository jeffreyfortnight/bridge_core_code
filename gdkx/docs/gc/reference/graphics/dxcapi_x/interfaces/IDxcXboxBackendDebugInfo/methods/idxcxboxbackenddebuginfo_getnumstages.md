---
author: sdgmiller
title: "GetNumStages"
description: "Get the number of hardware stages in the precompiled DXIL/PDB."
kindex: IDxcXboxBackendDebugInfo::GetNumStages
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxBackendDebugInfo::GetNumStages  

Get the number of hardware stages in the precompiled DXIL/PDB.

## Syntax  
  
```cpp
HRESULT GetNumStages(  
         UINT32 *pNumber  
)  
```  
  
### Parameters  
  
**pNumber* &nbsp;&nbsp;\_Out\_  
Type: UINT32  
  
Returns the number of available hardware stages.    
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
A precompiled DXIL/PDB could have many hardware stages. This method allows iterating through the available stages through `IDxcXboxBackendDebugInfo::GetStage`.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxBackendDebugInfo](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxBackendDebugInfo/idxcxboxbackenddebuginfo.md)

  
  

