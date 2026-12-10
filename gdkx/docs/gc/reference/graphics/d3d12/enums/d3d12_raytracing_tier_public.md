---
author: sdgmiller
title: "D3D12_RAYTRACING_TIER"
description: "Specifies the level of ray tracing support on the graphics device."
kindex: D3D12_RAYTRACING_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_TIER


Specifies the level of ray tracing support on the graphics device.



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_TIER
{
    D3D12_RAYTRACING_TIER_NOT_SUPPORTED = 0,
    D3D12_RAYTRACING_TIER_1_0 = 10
} D3D12_RAYTRACING_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_TIER_NOT_SUPPORTED | No support for ray tracing on the device.  Attempts to create any ray tracing-related object will fail, and using ray tracing-related APIs on command lists results in undefined behavior.  |
| D3D12_RAYTRACING_TIER_1_0 | The device supports tier 1 ray tracing functionality. In the current release, this tier represents all available ray tracing features.  |

## Remarks

To determine the supported ray tracing tier for a graphics device, pass [D3D12_FEATURE_DATA_D3D12_OPTIONS5](../structs/d3d12_feature_data_d3d12_options5_public.md) struct.
## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
