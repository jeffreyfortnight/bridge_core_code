---
author: sdgmiller
title: "D3D12_BARRIER_GROUP (Xbox Series consoles)"
description: "Describes a group of barriers of a given type."
kindex: D3D12_BARRIER_GROUP
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_barrier_group.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BARRIER_GROUP (Xbox Series consoles)  


Describes a group of barriers of a given type.



## Syntax

```cpp
typedef struct D3D12_BARRIER_GROUP
{
    D3D12_BARRIER_TYPE Type;
    UINT32 NumBarriers;
    const D3D12_GLOBAL_BARRIER  pGlobalBarriers;
    const D3D12_TEXTURE_BARRIER  pTextureBarriers;
    const D3D12_BUFFER_BARRIER  pBufferBarriers;
} D3D12_BARRIER_GROUP
```

### Members
*Type*  
Type: D3D12_BARRIER_TYPE

The type of barriers in the group.


*NumBarriers*  
Type: UINT32

The number of barriers in the group.


*pGlobalBarriers*  
Type: const D3D12_GLOBAL_BARRIER *

A pointer to an array of [D3D12_GLOBAL_BARRIER](./d3d12_global_barrier_public.md) structures, if *Type* is **D3D12_BARRIER_TYPE::D3D12_BARRIER_TYPE_GLOBAL**.


*pTextureBarriers*  
Type: const D3D12_TEXTURE_BARRIER *

A pointer to an array of [D3D12_TEXTURE_BARRIER](./d3d12_texture_barrier_public.md) structures, if *Type* is **D3D12_BARRIER_TYPE::D3D12_BARRIER_TYPE_TEXTURE**.


*pBufferBarriers*  
Type: const D3D12_BUFFER_BARRIER *

A pointer to an array of [D3D12_BUFFER_BARRIER](./d3d12_buffer_barrier_public.md) structures, if *Type* is **D3D12_BARRIER_TYPE::D3D12_BARRIER_TYPE_BUFFER**.


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

