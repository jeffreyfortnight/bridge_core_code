---
author: sdgmiller
title: "GetDebugInfoForStage"
description: "Queries Xbox hardware specific debug info for a single hardware shader stage."
kindex: IDxcXboxBackendDebugInfo::GetDebugInfoForStage
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxBackendDebugInfo::GetDebugInfoForStage  

Queries Xbox hardware specific debug info for a single hardware shader stage.

## Syntax  
  
```cpp
HRESULT GetDebugInfoForStage(  
         UINT32 hwStage,  
         IDxcBlob **ppResult  
)  
```  
  
### Parameters  
  
*hwStage* &nbsp;&nbsp;\_In\_  
Type: UINT32  
  
Hardware stage to query for. Can be obtained by calling `IDxcXboxBackendDebugInfo::GetStage`.
  
***ppResult* &nbsp;&nbsp;\_COM\_Outptr\_  
Type: IDxcBlob  
  
Returns the debug info.
  
  
### Return value  
Type: HRESULT
  
If the method succeeds, it returns `S\_OK`.
  
## Remarks  
  
A precompiled DXIL/PDB can have many hardware stages. This method allows querying debug info for every availabe hardware stage.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
**Library:** dxcompiler_x.lib (Xbox One), dxcompiler_xs.lib (Xbox Series)  
  
## See also  
[IDxcXboxBackendDebugInfo](../gc\reference\graphics\dxcapi_x\interfaces\IDxcXboxBackendDebugInfo/idxcxboxbackenddebuginfo.md)

  
  

