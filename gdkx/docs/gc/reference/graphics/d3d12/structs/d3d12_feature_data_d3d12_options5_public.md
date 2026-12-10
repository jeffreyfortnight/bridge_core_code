---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS5"
description: "Indicates the level of support that the adapter provides for render passes, ray tracing, and shader-resource view tier 3 tiled resources."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS5
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 1fe4dcffc0e48d88f61fbc14c6f357fac1a44163
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_d3d12_options5.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS5


Indicates the level of support that the adapter provides for render passes, ray tracing, and shader-resource view tier 3 tiled resources.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS5
{
    BOOL SRVOnlyTiledResourceTier3;
    D3D12_RENDER_PASS_TIER RenderPassesTier;
    D3D12_RAYTRACING_TIER RaytracingTier;
} D3D12_FEATURE_DATA_D3D12_OPTIONS5
```

### Members
*SRVOnlyTiledResourceTier3*  
Type: BOOL

A boolean value indicating whether the options require shader-resource view tier 3 tiled resource support. For more information, see [D3D12_TILED_RESOURCES_TIER](../enums/d3d12_tiled_resources_tier_public.md).


*RenderPassesTier*  
Type: D3D12_RENDER_PASS_TIER

The extent to which a device driver and/or the hardware efficiently supports render passes. See [D3D12_RENDERPASS_TIER](../enums/d3d12_render_pass_tier_public.md).



#### RaytracingTier

Specifies the level of ray tracing support on the graphics device. See [D3D12_RAYTRACING_TIER](../enums/d3d12_raytracing_tier_public.md).


*RaytracingTier*  
Type: D3D12_RAYTRACING_TIER



## Remarks

Pass [D3D12_FEATURE_D3D12_OPTIONS5](../enums/d3d12_feature_public.md) to [ID3D12Device::CheckFeatureSupport](../interfaces/id3d12device/methods/id3d12device_checkfeaturesupport_public.md) to retrieve a <b>D3D12_FEATURE_DATA_D3D12_OPTIONS5</b> structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
