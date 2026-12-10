---
author: sdgmiller
title: "GetStage"
description: "Query the hardware stage at a specific index."
kindex: IDxcXboxBackendDebugInfo::GetStage
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxBackendDebugInfo::GetStage  

Query the hardware stage at a specific index.

## Syntax  
  
```cpp
HRESULT GetStage(  
         UINT32 uIndex,  
         UINT32 *pOutStage  
)  
```  
  
### Parameters  
  
*uIndex* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
The index to query at. Must be smaller than the value returned from `IDxcXboxBackendDebugInfo::GetNumStages`.
  
**pOutStage* &nbsp;&nbsp;\_Out\_  
Type: UINT32  
  
The hardware shader stage at the index. The values of the stages are internally defined.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
The shader stage value can be used to call `IDxcXboxBackendDebugInfo::GetDebugInfoForStage`.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxBackendDebugInfo](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxBackendDebugInfo/idxcxboxbackenddebuginfo.md)

  
  

