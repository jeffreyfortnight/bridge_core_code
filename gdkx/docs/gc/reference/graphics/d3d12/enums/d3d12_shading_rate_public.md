---
author: sdgmiller
title: "D3D12_SHADING_RATE (Xbox Series consoles)"
description: "Defines constants that specify the shading rate (for variable-rate shading, or VRS)."
kindex: D3D12_SHADING_RATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shading_rate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADING_RATE (Xbox Series consoles)  


Defines constants that specify the shading rate (for variable-rate shading, or VRS). For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs).



## Syntax

```cpp
typedef enum D3D12_SHADING_RATE
{
    D3D12_SHADING_RATE_1X1 = 0,
    D3D12_SHADING_RATE_1X2 = 1,
    D3D12_SHADING_RATE_2X1 = 4,
    D3D12_SHADING_RATE_2X2 = 5,
    D3D12_SHADING_RATE_2X4 = 6,
    D3D12_SHADING_RATE_4X2 = 9,
    D3D12_SHADING_RATE_4X4 = 10
} D3D12_SHADING_RATE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADING_RATE_1X1 | Specifies no change to the shading rate.  |
| D3D12_SHADING_RATE_1X2 | Specifies that the shading rate should reduce vertical resolution 2x.  |
| D3D12_SHADING_RATE_2X1 | Specifies that the shading rate should reduce horizontal resolution 2x.  |
| D3D12_SHADING_RATE_2X2 | Specifies that the shading rate should reduce the resolution of both axes 2x.  |
| D3D12_SHADING_RATE_2X4 | Specifies that the shading rate should reduce horizontal resolution 2x, and reduce vertical resolution 4x.  |
| D3D12_SHADING_RATE_4X2 | Specifies that the shading rate should reduce horizontal resolution 4x, and reduce vertical resolution 2x.  |
| D3D12_SHADING_RATE_4X4 | Specifies that the shading rate should reduce the resolution of both axes 4x.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs)