---
author: sdgmiller
title: "D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER"
description: "Specifies the level of support for programmable sample positions that's offered by the adapter."
kindex: D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_programmable_sample_positions_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER


Specifies the level of support for programmable sample positions that's offered by the adapter.



## Syntax

```cpp
typedef enum D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER
{
    D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_NOT_SUPPORTED = 0,
    D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_1 = 1,
    D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_2 = 2
} D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_NOT_SUPPORTED | Indicates that there's no support for programmable sample positions.  |
| D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_1 | Indicates that there's tier 1 support for programmable sample positions. In tier 1, a single sample pattern can be specified to repeat for every pixel ([SetSamplePosition](../interfaces/id3d12graphicscommandlist1/methods/id3d12graphicscommandlist1_setsamplepositions_public.md) parameter <i>NumPixels</i> = 1) and ResolveSubResource is supported.  |
| D3D12_PROGRAMMABLE_SAMPLE_POSITIONS_TIER_2 | Indicates that there's tier 2 support for programmable sample positions. In tier 2, four separate sample patterns can be specified for each pixel in a 2x2 grid ([SetSamplePosition](../interfaces/id3d12graphicscommandlist1/methods/id3d12graphicscommandlist1_setsamplepositions_public.md) parameter <i>NumPixels</i> = 1) that repeats over the render-target or viewport, aligned on even coordinates .  |

## Remarks

This enum is used by the [D3D12_FEATURE_D3D12_DATA_OPTIONS2](../structs/d3d12_feature_data_d3d12_options2_public.md) structure to indicate the level of support offered for programmable sample positions.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
