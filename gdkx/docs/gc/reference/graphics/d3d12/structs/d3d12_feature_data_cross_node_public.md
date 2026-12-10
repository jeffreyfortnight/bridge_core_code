---
author: sdgmiller
title: "D3D12_FEATURE_DATA_CROSS_NODE"
description: "Indicates the level of support for the sharing of resources between different adapters&mdash;for example, multiple GPUs."
kindex: D3D12_FEATURE_DATA_CROSS_NODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_cross_node.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_CROSS_NODE


Indicates the level of support for the sharing of resources between different adapters&mdash;for example, multiple GPUs.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_CROSS_NODE
{
    D3D12_CROSS_NODE_SHARING_TIER SharingTier;
    BOOL AtomicShaderInstructions;
} D3D12_FEATURE_DATA_CROSS_NODE
```

### Members
*SharingTier*  
Type: D3D12_CROSS_NODE_SHARING_TIER

Indicates the tier of cross-adapter sharing support.


*AtomicShaderInstructions*  
Type: BOOL

Indicates there is support for shader instructions which operate across adapters.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also