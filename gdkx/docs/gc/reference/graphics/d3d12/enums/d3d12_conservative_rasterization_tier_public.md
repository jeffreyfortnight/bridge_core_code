---
author: sdgmiller
title: "D3D12_CONSERVATIVE_RASTERIZATION_TIER"
description: "Identifies the tier level of conservative rasterization."
kindex: D3D12_CONSERVATIVE_RASTERIZATION_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_conservative_rasterization_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CONSERVATIVE_RASTERIZATION_TIER


Identifies the tier level of conservative rasterization.



## Syntax

```cpp
typedef enum D3D12_CONSERVATIVE_RASTERIZATION_TIER
{
    D3D12_CONSERVATIVE_RASTERIZATION_TIER_NOT_SUPPORTED = 0,
    D3D12_CONSERVATIVE_RASTERIZATION_TIER_1 = 1,
    D3D12_CONSERVATIVE_RASTERIZATION_TIER_2 = 2,
    D3D12_CONSERVATIVE_RASTERIZATION_TIER_3 = 3
} D3D12_CONSERVATIVE_RASTERIZATION_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CONSERVATIVE_RASTERIZATION_TIER_NOT_SUPPORTED | Conservative rasterization is not supported.  |
| D3D12_CONSERVATIVE_RASTERIZATION_TIER_1 | Tier 1 enforces a maximum 1/2 pixel uncertainty region and does not support post-snap degenerates. This is good for tiled rendering, a texture atlas, light map generation and sub-pixel shadow maps.  |
| D3D12_CONSERVATIVE_RASTERIZATION_TIER_2 | Tier 2 reduces the maximum uncertainty region to 1/256 and requires post-snap degenerates not be culled. This tier is helpful for CPU-based algorithm acceleration (such as voxelization).  |
| D3D12_CONSERVATIVE_RASTERIZATION_TIER_3 | Tier 3 maintains a maximum 1/256 uncertainty region and adds support for inner input coverage. Inner input coverage adds the new value <code>SV_InnerCoverage</code> to High Level Shading Language (HLSL). This is a 32-bit scalar integer that can be specified on input to a pixel shader, and represents the underestimated conservative rasterization information (that is, whether a pixel is guaranteed-to-be-fully covered). This tier is helpful for occlusion culling.  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Conservative Rasterization](https://learn.microsoft.com/windows/desktop/direct3d12/conservative-rasterization)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[D3D12_CONSERVATIVE_RASTERIZATION_MODE](./d3d12_conservative_rasterization_mode_public.md)

