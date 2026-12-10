---
author: sdgmiller
title: "D3D12_TRI_STATE"
description: "Defines constants that specify a tri-state"
kindex: D3D12_TRI_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: ee39cd6ebd7a88c2e3f0aa4aadc07222ebcb8968
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_tri_state.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TRI_STATE


Defines constants that specify a tri-state


## Syntax

```cpp
typedef enum D3D12_TRI_STATE
{
    D3D12_TRI_STATE_UNKNOWN = 0,
    D3D12_TRI_STATE_FALSE = 0,
    D3D12_TRI_STATE_TRUE = 0
} D3D12_TRI_STATE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_TRI_STATE_UNKNOWN | Specifies an undefined state.  |
| D3D12_TRI_STATE_FALSE | Specifies a false state.  |
| D3D12_TRI_STATE_TRUE | Specifies a true state.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also