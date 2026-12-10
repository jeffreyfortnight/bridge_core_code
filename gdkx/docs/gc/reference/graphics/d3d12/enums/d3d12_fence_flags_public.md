---
author: sdgmiller
title: "D3D12_FENCE_FLAGS"
description: "Specifies fence options. (D3D12_FENCE_FLAGS)"
kindex: D3D12_FENCE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_fence_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FENCE_FLAGS


Specifies fence options.



## Syntax

```cpp
typedef enum D3D12_FENCE_FLAGS
{
    D3D12_FENCE_FLAG_NONE = 0,
    D3D12_FENCE_FLAG_SHARED = 1,
    D3D12_FENCE_FLAG_SHARED_CROSS_ADAPTER = 2,
    D3D12_FENCE_FLAG_NON_MONITORED = 4
} D3D12_FENCE_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FENCE_FLAG_NONE | No options are specified.  |
| D3D12_FENCE_FLAG_SHARED | The fence is shared.  |
| D3D12_FENCE_FLAG_SHARED_CROSS_ADAPTER | The fence is shared with another GPU adapter.  |
| D3D12_FENCE_FLAG_NON_MONITORED | The fence is of the non-monitored type. Non-monitored fences should only be used when the adapter doesn't support monitored fences, or when a fence is shared with an adapter that doesn't support monitored fences.  |

## Remarks

This enum is used by the [ID3D12Device::CreateFence](../interfaces/id3d12device/methods/id3d12device_createfence_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
