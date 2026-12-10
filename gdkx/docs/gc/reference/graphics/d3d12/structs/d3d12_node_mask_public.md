---
author: sdgmiller
title: "D3D12_NODE_MASK"
description: "A state subobject that identifies the GPU nodes to which the state object applies."
kindex: D3D12_NODE_MASK
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 42ef1fa208e5a6dbb3bed71062ed93d935e1ffd1
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_node_mask.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_NODE_MASK


A state subobject that identifies the GPU nodes to which the state object applies.



## Syntax

```cpp
typedef struct D3D12_NODE_MASK
{
    UINT NodeMask;
} D3D12_NODE_MASK
```

### Members
*NodeMask*  
Type: UINT

The node mask.


## Remarks

This subobject is optional. In its absence, the state object applies to all available nodes.  If a node mask subobject has been associated with any part of a state object, a node mask association must be made to all exports in a state object (including imported collections) and all node mask subobjects that are referenced must have matching content.

> **Important:**  
> On some versions of the DirectX Runtime, specifying a node via **D3D12_NODE_MASK** in a [**D3D12_STATE_SUBOBJECT**](./d3d12_state_subobject_public.md) with type [**D3D12_STATE_SUBOBJECT_TYPE_NODE_MASK**](../../d3d12_xs/enums/d3d12_state_subobject_type_xs.md), the runtime will incorrectly handle a node mask value of `0`, which should use node #1, which will lead to errors when attempting to use the state object later. Specify an explicit node value of 1, or omit the **D3D12_NODE_MASK** subobject to avoid this issue.
## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

