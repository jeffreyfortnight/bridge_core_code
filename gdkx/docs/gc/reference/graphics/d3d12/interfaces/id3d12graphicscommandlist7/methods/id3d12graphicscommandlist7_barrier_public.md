---
author: sdgmiller
title: "Barrier (Xbox Series consoles)"
description: "Adds a collection of barriers into a graphics command list recording."
kindex: ID3D12GraphicsCommandList7::Barrier
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 9c22aebb05e071adc7efd0a3a715b0f9ef04588f
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12graphicscommandlist7-barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12GraphicsCommandList7::Barrier (Xbox Series consoles)  


Adds a collection of barriers into a graphics command list recording.

Requires the DirectX 12 Agility SDK 1.7 or later.


## Syntax

```cpp
void Barrier(
    UINT32 NumBarrierGroups,
    const D3D12_BARRIER_GROUP  pBarrierGroups
)
```

### Parameters
*NumBarrierGroups*  
Type: UINT32

Number of barrier groups pointed to by *pBarrierGroups*.


*pBarrierGroups*  
Type: const D3D12_BARRIER_GROUP *

Pointer to an array of [D3D12_BARRIER_GROUP](../../../structs/d3d12_barrier_group_public.md) objects.


### Return value
Type: void

None.

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
