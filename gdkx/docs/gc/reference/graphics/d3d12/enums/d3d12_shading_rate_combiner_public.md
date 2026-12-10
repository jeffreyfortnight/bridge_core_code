---
author: sdgmiller
title: "D3D12_SHADING_RATE_COMBINER"
description: "Defines constants that specify a shading rate combiner (for variable-rate shading, or VRS)."
kindex: D3D12_SHADING_RATE_COMBINER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shading_rate_combiner.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADING_RATE_COMBINER


Defines constants that specify a shading rate combiner (for variable-rate shading, or VRS). For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs).



## Syntax

```cpp
typedef enum D3D12_SHADING_RATE_COMBINER
{
    D3D12_SHADING_RATE_COMBINER_PASSTHROUGH = 0,
    D3D12_SHADING_RATE_COMBINER_OVERRIDE = 1,
    D3D12_SHADING_RATE_COMBINER_MIN = 2,
    D3D12_SHADING_RATE_COMBINER_MAX = 3,
    D3D12_SHADING_RATE_COMBINER_SUM = 4
} D3D12_SHADING_RATE_COMBINER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADING_RATE_COMBINER_PASSTHROUGH | Specifies the combiner `C.xy = A.xy`, for combiner (C) and inputs (A and B).  |
| D3D12_SHADING_RATE_COMBINER_OVERRIDE | Specifies the combiner `C.xy = B.xy`, for combiner (C) and inputs (A and B).  |
| D3D12_SHADING_RATE_COMBINER_MIN | Specifies the combiner `C.xy = max(A.xy, B.xy)`, for combiner (C) and inputs (A and B).  |
| D3D12_SHADING_RATE_COMBINER_MAX | Specifies the combiner `C.xy = min(A.xy, B.xy)`, for combiner (C) and inputs (A and B).  |
| D3D12_SHADING_RATE_COMBINER_SUM | Specifies the combiner C.xy = min(maxRate, A.xy + B.xy)`, for combiner (C) and inputs (A and B).  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs)