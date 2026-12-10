---
author: sdgmiller
title: "SetCompileTimeShaderPdbPathX (Xbox Series consoles)"
description: "Used to specify the path where the driver saves the Raytracing PSO PDBs."
kindex: SetCompileTimeShaderPdbPathX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# SetCompileTimeShaderPdbPathX (Xbox Series consoles)  

Used to specify the path (on the console, or on the PC for the offline compilation scenario) where the driver saves the Raytracing PSO PDBs. If the title doesn't call this API, no PDB is saved during the call.  

## Syntax  



```cpp
void SetCompileTimeShaderPdbPathX(
  const wchar_t* pShaderPdbPath
)
```

### Parameters  

*pShaderPdbPath* &nbsp;&nbsp;\_In\_
Type: const wchar_t*  

Path where the driver saves the PDBs.  

## Requirements  

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[ID3D12Device8](./id3d12device8_serializestateobjectx.md)  


