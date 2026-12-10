---
author: sdgmiller
title: "D3D12_DXIL_LIBRARY_DESC (Xbox Series consoles)"
description: "Describes a DXIL library state subobject that can be included in a state object."
kindex: D3D12_DXIL_LIBRARY_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dxil_library_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DXIL_LIBRARY_DESC (Xbox Series consoles)  


Describes a DXIL library state subobject that can be included in a state object.



## Syntax

```cpp
typedef struct D3D12_DXIL_LIBRARY_DESC
{
    D3D12_SHADER_BYTECODE DXILLibrary;
    UINT NumExports;
    D3D12_EXPORT_DESC  pExports;
} D3D12_DXIL_LIBRARY_DESC
```

### Members
*DXILLibrary*  
Type: D3D12_SHADER_BYTECODE

The library to include in the state object.  Must have been compiled with library target 6.3 or higher.  It is fine to specify the same library multiple times either in the same state object / collection or across multiple, as long as the names exported each time don't conflict in a given state object.


*NumExports*  
Type: UINT

The size of <i>pExports</i> array.  If 0, everything gets exported from the library.



#### pExports

Optional exports array.  For more information, see [D3D12_EXPORT_DESC](./d3d12_export_desc_public.md).


*pExports*  
Type: D3D12_EXPORT_DESC *

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

