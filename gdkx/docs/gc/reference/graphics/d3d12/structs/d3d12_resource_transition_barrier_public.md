---
author: sdgmiller
title: "D3D12_RESOURCE_TRANSITION_BARRIER"
description: "Describes the transition of subresources between different usages."
kindex: D3D12_RESOURCE_TRANSITION_BARRIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_resource_transition_barrier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_TRANSITION_BARRIER


Describes the transition of subresources between different usages.



## Syntax

```cpp
typedef struct D3D12_RESOURCE_TRANSITION_BARRIER
{
    ID3D12Resource  pResource;
    UINT Subresource;
    D3D12_RESOURCE_STATES StateBefore;
    D3D12_RESOURCE_STATES StateAfter;
} D3D12_RESOURCE_TRANSITION_BARRIER
```

### Members
*pResource*  
Type: ID3D12Resource *

A pointer to the [ID3D12Resource](../../d3d12_xs/interfaces/ID3D12Resource/id3d12resource_xs.md) object that represents the resource used in the transition.


*Subresource*  
Type: UINT

The index of the subresource for the transition.
Use the <b>D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES</b> flag ( 0xffffffff ) to transition all subresources in a resource at the same time.


*StateBefore*  
Type: D3D12_RESOURCE_STATES

The "before" usages of the subresources, as a bitwise-OR'd combination of [D3D12_RESOURCE_STATES](../../d3d12_x/enums/d3d12_resource_states.md) enumeration constants.


*StateAfter*  
Type: D3D12_RESOURCE_STATES

The "after" usages of the subresources, as a bitwise-OR'd combination of [D3D12_RESOURCE_STATES](../../d3d12_x/enums/d3d12_resource_states.md) enumeration constants.


## Remarks

This struct is used by the <b>Transition</b> member of the
[D3D12_RESOURCE_BARRIER](./d3d12_resource_barrier_public.md) struct.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Using Resource Barriers to Synchronize Resource States in Direct3D 12](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12)

