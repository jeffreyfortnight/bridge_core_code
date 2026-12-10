---
author: sdgmiller
title: "D3D12_AXIS_SHADING_RATE (Xbox Series consoles)"
description: "Defines constants that specify the shading rate (for variable-rate shading, or VRS) along a horizontal or vertical axis."
kindex: D3D12_AXIS_SHADING_RATE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_axis_shading_rate.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_AXIS_SHADING_RATE (Xbox Series consoles)  


Defines constants that specify the shading rate (for variable-rate shading, or VRS) along a horizontal or vertical axis. For more info, see [Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs).



## Syntax

```cpp
typedef enum D3D12_AXIS_SHADING_RATE
{
    D3D12_AXIS_SHADING_RATE_1X = 0,
    D3D12_AXIS_SHADING_RATE_2X = 1,
    D3D12_AXIS_SHADING_RATE_4X = 2
} D3D12_AXIS_SHADING_RATE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_AXIS_SHADING_RATE_1X | Specifies a 1x shading rate for the axis.  |
| D3D12_AXIS_SHADING_RATE_2X | Specifies a 2x shading rate for the axis.  |
| D3D12_AXIS_SHADING_RATE_4X | Specifies a 4x shading rate for the axis.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also

[Variable-rate shading (VRS)](https://learn.microsoft.com/windows/desktop/direct3d12/vrs)