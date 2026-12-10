---
author: sdgmiller
title: "LifetimeStateUpdated"
description: "Called when the lifetime state of a lifetime-tracked object changes."
kindex: ID3D12LifetimeOwner::LifetimeStateUpdated
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12lifetimeowner-lifetimestateupdated.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12LifetimeOwner::LifetimeStateUpdated


Called when the lifetime state of a lifetime-tracked object changes.


## Syntax

```cpp
void LifetimeStateUpdated(
    D3D12_LIFETIME_STATE NewState
)
```

### Parameters
*NewState*  
Type: D3D12_LIFETIME_STATE

The new state.


### Return value
Type: void

None.

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also