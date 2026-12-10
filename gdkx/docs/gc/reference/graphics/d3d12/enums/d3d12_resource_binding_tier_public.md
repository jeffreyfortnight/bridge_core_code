---
author: sdgmiller
title: "D3D12_RESOURCE_BINDING_TIER"
description: "Identifies the tier of resource binding being used."
kindex: D3D12_RESOURCE_BINDING_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_resource_binding_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESOURCE_BINDING_TIER


Identifies the tier of resource binding being used.



## Syntax

```cpp
typedef enum D3D12_RESOURCE_BINDING_TIER
{
    D3D12_RESOURCE_BINDING_TIER_1 = 1,
    D3D12_RESOURCE_BINDING_TIER_2 = 2,
    D3D12_RESOURCE_BINDING_TIER_3 = 3
} D3D12_RESOURCE_BINDING_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RESOURCE_BINDING_TIER_1 | Tier 1. See [Hardware Tiers](https://learn.microsoft.com/windows/desktop/direct3d12/hardware-support).  |
| D3D12_RESOURCE_BINDING_TIER_2 | Tier 2. See [Hardware Tiers](https://learn.microsoft.com/windows/desktop/direct3d12/hardware-support).  |
| D3D12_RESOURCE_BINDING_TIER_3 | Tier 3. See [Hardware Tiers](https://learn.microsoft.com/windows/desktop/direct3d12/hardware-support).  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Hardware Tiers](https://learn.microsoft.com/windows/desktop/direct3d12/hardware-support)
