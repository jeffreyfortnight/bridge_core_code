---
author: sdgmiller
title: "D3D12_VIEW_INSTANCING_TIER"
description: "Indicates the tier level at which view instancing is supported."
kindex: D3D12_VIEW_INSTANCING_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_view_instancing_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VIEW_INSTANCING_TIER


Indicates the tier level at which view instancing is supported.



## Syntax

```cpp
typedef enum D3D12_VIEW_INSTANCING_TIER
{
    D3D12_VIEW_INSTANCING_TIER_NOT_SUPPORTED = 0,
    D3D12_VIEW_INSTANCING_TIER_1 = 1,
    D3D12_VIEW_INSTANCING_TIER_2 = 2,
    D3D12_VIEW_INSTANCING_TIER_3 = 3
} D3D12_VIEW_INSTANCING_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_VIEW_INSTANCING_TIER_NOT_SUPPORTED | View instancing is not supported.  |
| D3D12_VIEW_INSTANCING_TIER_1 | View instancing is supported by draw-call level looping only.  |
| D3D12_VIEW_INSTANCING_TIER_2 | View instancing is supported by draw-call level looping at worst, but the GPU can perform view instancing more efficiently in certain circumstances which are architecture-dependent.  |
| D3D12_VIEW_INSTANCING_TIER_3 | View instancing is supported and instancing begins with the first shader stage that references SV_ViewID or with rasterization if no shader stage references SV_ViewID. This means that redundant work is eliminated across view instances when it's not dependent on SV_ViewID. Before rasterization, work that doesn't directly depend on SV_ViewID is shared across all views; only work that depends on SV_ViewID is repeated for each view.  <div class="alert"><b>Note</b>  If a hull shader produces tessellation factors that are dependent on SV_ViewID, then tessellation and all subsequent work must be repeated per-view. Similarly, if the amount of geometry produced by the geometry shader depends on SV_ViewID, then the geometry shader must be repeated per-view before proceeding to rasterization.</div> <div> </div> View instance masking only effects whether work that directly depends on SV_ViewID is performed, not the entire loop iteration (per-view). If the view instance mask is non-0, some work that depends on SV_ViewID might still be performed on masked-off pixels but will have no externally-visible effect; for example, no UAV writes are performed and clipping/rasterization is not invoked. If the view instance mask is 0 no work is performed, including work that's not dependent on SV_ViewID.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)