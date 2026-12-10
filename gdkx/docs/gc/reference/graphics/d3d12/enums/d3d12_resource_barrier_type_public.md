---
author: sdgmiller
title: "D3D12_RESOURCE_BARRIER_TYPE"
description: "Specifies a type of resource barrier (transition in resource use) description."
kindex: D3D12_RESOURCE_BARRIER_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_resource_barrier_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_BARRIER_TYPE


Specifies a type of resource barrier (transition in resource use) description.



## Syntax

```cpp
typedef enum D3D12_RESOURCE_BARRIER_TYPE
{
    D3D12_RESOURCE_BARRIER_TYPE_TRANSITION = 0,
    D3D12_RESOURCE_BARRIER_TYPE_ALIASING = 0,
    D3D12_RESOURCE_BARRIER_TYPE_UAV = 0
} D3D12_RESOURCE_BARRIER_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_BARRIER_TYPE_TRANSITION | A transition barrier that indicates a transition of a set of subresources between different usages. The caller must specify the before and after usages of the subresources.  |
| D3D12_RESOURCE_BARRIER_TYPE_ALIASING | An aliasing barrier that indicates a transition between usages of 2 different resources that have mappings into the same tile pool. The caller can specify both the before and the after resource. Note that one or both resources can be <b>NULL</b>, which indicates that any tiled resource could cause aliasing.  |
| D3D12_RESOURCE_BARRIER_TYPE_UAV | An unordered access view (UAV) barrier that indicates all UAV accesses (reads or writes) to a particular resource must complete before any future UAV accesses (read or write) can begin.  |

## Remarks

This enum is used in the <b>D3D12_RESOURCE_BARRIER_TYPE</b> structure. Use these values with the [ID3D12GraphicsCommandList::ResourceBarrier](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_resourcebarrier_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
