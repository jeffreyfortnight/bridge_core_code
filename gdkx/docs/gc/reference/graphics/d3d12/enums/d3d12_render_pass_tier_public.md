---
author: sdgmiller
title: "D3D12_RENDER_PASS_TIER"
description: "Specifies the level of support for render passes on a graphics device."
kindex: D3D12_RENDER_PASS_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_render_pass_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_PASS_TIER


Specifies the level of support for render passes on a graphics device.



## Syntax

```cpp
typedef enum D3D12_RENDER_PASS_TIER
{
    D3D12_RENDER_PASS_TIER_0 = 0,
    D3D12_RENDER_PASS_TIER_1 = 1,
    D3D12_RENDER_PASS_TIER_2 = 2
} D3D12_RENDER_PASS_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RENDER_PASS_TIER_0 | The user-mode display driver hasn't implemented render passes, and so the feature is provided only via software emulation. Render passes might not provide a performance advantage at this level of support.  |
| D3D12_RENDER_PASS_TIER_1 | The render passes feature is implemented by the user-mode display driver, and render target/depth buffer writes may be accelerated. Unordered access view (UAV) writes are not efficiently supported within the render pass.  |
| D3D12_RENDER_PASS_TIER_2 | The render passes feature is implemented by the user-mode display driver, render target/depth buffer writes may be accelerated, and unordered access view (UAV) writes (provided that writes in a render pass are not read until a subsequent render pass) are likely to be more efficient than issuing the same work without using a render pass.  |

## Remarks

To determine the level of support for render passes for a graphics device, pass [D3D12_FEATURE_DATA_D3D12_OPTIONS5](../structs/d3d12_feature_data_d3d12_options5_public.md) struct.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Rendering](https://learn.microsoft.com/windows/desktop/direct3d12/rendering)
