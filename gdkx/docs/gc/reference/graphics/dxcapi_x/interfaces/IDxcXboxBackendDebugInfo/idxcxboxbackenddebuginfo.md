---
author: sdgmiller
title: "IDxcXboxBackendDebugInfo"
description: "Interface for querying Xbox hardware specific debug info from DXIL."
kindex: IDxcXboxBackendDebugInfo
ms.author: hanbyang
ms.topic: reference
edited: 05/12/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# IDxcXboxBackendDebugInfo  

  

## Syntax  
  
```cpp  
class IDxcXboxBackendDebugInfo : public IUnknown  
```  
  
  
## Methods  
  
| Method | Description |  
| --- | --- |  
| [GetDebugInfoForStage](./methods/idxcxboxbackenddebuginfo_getdebuginfoforstage.md) | Queries Xbox hardware specific debug info for a single hardware shader stage. |  
| [GetNumStages](./methods/idxcxboxbackenddebuginfo_getnumstages.md) | Get the number of hardware stages in the precompiled DXIL/PDB. |  
| [GetStage](./methods/idxcxboxbackenddebuginfo_getstage.md) | Query the hardware stage at a specific index. |  
| [IDxcXboxBackendDebugInfo::Load](./methods/idxcxboxbackenddebuginfo_load.md) | Load a precompiled DXIL or PDB into the interface. |  

  
## Remarks  
  
This interface is intended for internal/tool use.
  
## Requirements  
  
**Header:** dxcapi_x.h (Xbox One), dxcapi_xs.h (Xbox Series)   
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
## See also  
[dxcapi_x](../gc\reference\graphics\dxcapi_x/dxcapi_x_members.md)  

  
  
  


