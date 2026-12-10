---
author: sdgmiller
title: "D3D12_RESOURCE_BARRIER"
description: "Describes a resource barrier (transition in resource use)."
kindex: D3D12_RESOURCE_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 76216716ea0b4912c8905eaa4aa1b0c91c33d0a9
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_BARRIER


Describes a resource barrier (transition in resource use).



## Syntax

```cpp
typedef struct D3D12_RESOURCE_BARRIER
{
    D3D12_RESOURCE_BARRIER_TYPE Type;
    D3D12_RESOURCE_BARRIER_FLAGS Flags;
    D3D12_RESOURCE_TRANSITION_BARRIER Transition;
    D3D12_RESOURCE_ALIASING_BARRIER Aliasing;
    D3D12_RESOURCE_UAV_BARRIER UAV;
} D3D12_RESOURCE_BARRIER
```

### Members
*Type*  
Type: D3D12_RESOURCE_BARRIER_TYPE

A [D3D12_RESOURCE_BARRIER_TYPE](../enums/d3d12_resource_barrier_type_public.md)-typed value that specifies the type of resource barrier.
This member determines which type to use in the union below.


*Flags*  
Type: D3D12_RESOURCE_BARRIER_FLAGS

Specifies a [D3D12_RESOURCE_BARRIER_FLAGS](../../d3d12_x/enums/d3d12_resource_barrier_flags.md) enumeration constant such as for "begin only" or "end only".


*Transition*  
Type: D3D12_RESOURCE_TRANSITION_BARRIER

A [D3D12_RESOURCE_TRANSITION_BARRIER](./d3d12_resource_transition_barrier_public.md) structure that describes the transition of subresources between different usages.
Members specify the before and after usages of the subresources.


*Aliasing*  
Type: D3D12_RESOURCE_ALIASING_BARRIER

A
[D3D12_RESOURCE_ALIASING_BARRIER](./d3d12_resource_aliasing_barrier_public.md) structure that describes the transition between usages of two different resources that have mappings into the same heap.


*UAV*  
Type: D3D12_RESOURCE_UAV_BARRIER

A
[D3D12_RESOURCE_UAV_BARRIER](./d3d12_resource_uav_barrier_public.md) structure that describes a resource in which all UAV accesses (reads or writes) must complete before any future UAV accesses (read or write) can begin.


## Remarks

This structure is used by the [ID3D12GraphicsCommandList::ResourceBarrier](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resourcebarrier_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12)

