---
author: sdgmiller
title: "D3D12_VARIABLE_SHADING_RATE_TIER"
description: "Defines constants that specify a shading rate tier (for variable-rate shading, or VRS)."
kindex: D3D12_VARIABLE_SHADING_RATE_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_variable_shading_rate_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VARIABLE_SHADING_RATE_TIER


Defines constants that specify a shading rate tier (for variable-rate shading, or VRS). For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs).



## Syntax

```cpp
typedef enum D3D12_VARIABLE_SHADING_RATE_TIER
{
    D3D12_VARIABLE_SHADING_RATE_TIER_NOT_SUPPORTED = 0,
    D3D12_VARIABLE_SHADING_RATE_TIER_1 = 1,
    D3D12_VARIABLE_SHADING_RATE_TIER_2 = 2
} D3D12_VARIABLE_SHADING_RATE_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_VARIABLE_SHADING_RATE_TIER_NOT_SUPPORTED | Specifies that variable-rate shading is not supported.  |
| D3D12_VARIABLE_SHADING_RATE_TIER_1 | Specifies that variable-rate shading tier 1 is supported.  |
| D3D12_VARIABLE_SHADING_RATE_TIER_2 | Specifies that variable-rate shading tier 2 is supported.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs)