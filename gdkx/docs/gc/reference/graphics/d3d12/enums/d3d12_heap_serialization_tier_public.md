---
author: sdgmiller
title: "D3D12_HEAP_SERIALIZATION_TIER"
description: "Defines constants that specify heap serialization support."
kindex: D3D12_HEAP_SERIALIZATION_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_heap_serialization_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HEAP_SERIALIZATION_TIER


Defines constants that specify heap serialization support.



## Syntax

```cpp
typedef enum D3D12_HEAP_SERIALIZATION_TIER
{
    D3D12_HEAP_SERIALIZATION_TIER_0 (0) = 0,
    D3D12_HEAP_SERIALIZATION_TIER_10 (10) = 0
} D3D12_HEAP_SERIALIZATION_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_HEAP_SERIALIZATION_TIER_0 (0) | Indicates that heap serialization is not supported.  |
| D3D12_HEAP_SERIALIZATION_TIER_10 (10) | Indicates that heap serialization is supported. Your application can serialize resource data in heaps through copying APIs such as [CopyResource](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copyresource_public.md), without necessarily requiring an explicit [state transition](https://learn.microsoft.com/windows/desktop/direct3d12/using-resource-barriers-to-synchronize-resource-states-in-direct3d-12#implicit-state-transitions) of resources on those heaps.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also
