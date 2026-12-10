---
author: sdgmiller
title: "D3D12_RESOURCE_UAV_BARRIER"
description: "Represents a resource in which all UAV accesses must complete before any future UAV accesses can begin."
kindex: D3D12_RESOURCE_UAV_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_uav_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_UAV_BARRIER


Represents a resource in which all UAV accesses must complete before any future UAV accesses can begin.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_UAV_BARRIER
{
    ID3D12Resource  pResource;
} D3D12_RESOURCE_UAV_BARRIER
```

### Members
*pResource*  
Type: ID3D12Resource *

The resource used in the transition, as a pointer to [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md).


## Remarks

This struct represents a resource in which all unordered access view (UAV) accesses (reads or writes) must complete before any future UAV accesses (read or write) can begin.


This structure is a member of the [D3D12_RESOURCE_BARRIER](./d3d12_resource_barrier_public.md) structure.


You don't need to insert a UAV barrier between 2 draw or dispatch calls that only read a UAV.
Additionally, you don't need to insert a UAV barrier between 2 draw or dispatch calls that write to the same UAV if you know that it's safe to execute the UAV accesses in any order.
The resource can be <b>NULL</b>, which indicates that any UAV access could require the barrier.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12)

