---
author: sdgmiller
title: "D3D12_LIFETIME_STATE"
description: "Defines constants that specify the lifetime state of a lifetime-tracked object."
kindex: D3D12_LIFETIME_STATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_lifetime_state.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_LIFETIME_STATE


Defines constants that specify the lifetime state of a lifetime-tracked object.



## Syntax

```cpp
typedef enum D3D12_LIFETIME_STATE
{
    D3D12_LIFETIME_STATE_IN_USE = 0,
    D3D12_LIFETIME_STATE_NOT_IN_USE = 0
} D3D12_LIFETIME_STATE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_LIFETIME_STATE_IN_USE | Specifies that the lifetime-tracked object is in use.  |
| D3D12_LIFETIME_STATE_NOT_IN_USE | Specifies that the lifetime-tracked object is not in use.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also