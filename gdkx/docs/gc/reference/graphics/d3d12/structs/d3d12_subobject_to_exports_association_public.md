---
author: sdgmiller
title: "D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION"
description: "Associates a subobject defined directly in a state object with shader exports."
kindex: D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subobject_to_exports_association.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION


Associates a subobject defined directly in a state object with shader exports.



## Syntax

```cpp
typedef struct D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION
{
    const D3D12_STATE_SUBOBJECT  pSubobjectToAssociate;
    UINT NumExports;
    LPCWSTR  pExports;
} D3D12_SUBOBJECT_TO_EXPORTS_ASSOCIATION
```

### Members
*pSubobjectToAssociate*  
Type: const D3D12_STATE_SUBOBJECT *

Pointer to the subobject in current state object to define an association to.


*NumExports*  
Type: UINT

Size of the <i>pExports</i> array.  If 0, this is being explicitly defined as a default association.  Another way to define a default association is to omit this subobject association for that subobject completely.


*pExports*  
Type: LPCWSTR *

The array of exports with which the subobject is associated.


## Remarks

Depending on the flags specified in the optional [D3D12_STATE_OBJECT_CONFIG](./d3d12_state_object_config_public.md) subobject for opting into cross linkage, the exports being associated don't necessarily have to be present in the current state object, or one that has been seen yet, to be resolved later, on raytracing pipeline state object (RTPSO) creation for example.
## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

