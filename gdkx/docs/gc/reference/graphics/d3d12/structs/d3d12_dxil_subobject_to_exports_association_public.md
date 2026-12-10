---
author: sdgmiller
title: "D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION (Xbox Series consoles)"
description: "This subobject is unsupported in the current release."
kindex: D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_dxil_subobject_to_exports_association.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION (Xbox Series consoles)  


This subobject is unsupported in the current release.



## Syntax

```cpp
typedef struct D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION
{
    LPCWSTR SubobjectToAssociate;
    UINT NumExports;
    LPCWSTR  pExports;
} D3D12_DXIL_SUBOBJECT_TO_EXPORTS_ASSOCIATION
```

### Members
*SubobjectToAssociate*  
Type: LPCWSTR



*NumExports*  
Type: UINT

Size of the <i>pExports</i> array.  If 0, this is being explicitly defined as a default association.  Another way to define a default association is to omit this subobject association for that subobject completely.


*pExports*  
Type: LPCWSTR *

The array of exports with which the subobject is associated.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles