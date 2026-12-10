---
author: sdgmiller
title: "D3D12_RESOURCE_ALIASING_BARRIER"
description: "Describes the transition between usages of two different resources that have mappings into the same heap."
kindex: D3D12_RESOURCE_ALIASING_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_aliasing_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_ALIASING_BARRIER


Describes the transition between usages of two different resources that have mappings into the same heap.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_ALIASING_BARRIER
{
    ID3D12Resource  pResourceBefore;
    ID3D12Resource  pResourceAfter;
} D3D12_RESOURCE_ALIASING_BARRIER
```

### Members
*pResourceBefore*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md) object that represents the before resource used in the transition.


*pResourceAfter*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md) object that represents the after resource used in the transition.


## Remarks

This structure is a member of the [D3D12_RESOURCE_BARRIER](./d3d12_resource_barrier_public.md) structure.


Both the before and the after resources can be specified or one or both resources can be <b>NULL</b>, which indicates that any placed or reserved resource could cause aliasing.


Refer to the usage models described in [CreatePlacedResource](../interfaces/id3d12device/methods/id3d12device_createplacedresource_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12)

