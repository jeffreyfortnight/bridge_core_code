---
author: sdgmiller
title: "D3D12_STATE_SUBOBJECT"
description: "Represents a subobject within a state object description. Use with D3D12_STATE_OBJECT_DESC."
kindex: D3D12_STATE_SUBOBJECT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 5840b753aa0702f271581efefd75a4eea2b0c93f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_state_subobject.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATE_SUBOBJECT


Represents a subobject within a state object description. Use with [D3D12_STATE_OBJECT_DESC](./d3d12_state_object_desc_public.md).



## Syntax

```cpp
typedef struct D3D12_STATE_SUBOBJECT
{
    D3D12_STATE_SUBOBJECT_TYPE Type;
    const void  pDesc;
} D3D12_STATE_SUBOBJECT
```

### Members
*Type*  
Type: D3D12_STATE_SUBOBJECT_TYPE

A [D3D12_STATE_SUBOBJECT_TYPE](../../d3d12_xs/enums/d3d12_state_subobject_type_xs.md) specifying the type of the state subobject.


*pDesc*  
Type: const void *

Pointer to state object description of the type specified in the *Type* parameter.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

