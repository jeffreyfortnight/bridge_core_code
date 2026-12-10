---
author: sdgmiller
title: "D3D12_SHADER_MIN_PRECISION_SUPPORT"
description: "Describes minimum precision support options for shaders in the current graphics driver."
kindex: D3D12_SHADER_MIN_PRECISION_SUPPORT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_min_precision_support.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_MIN_PRECISION_SUPPORT


Describes minimum precision support options for shaders in the current graphics driver.



## Syntax

```cpp
typedef enum D3D12_SHADER_MIN_PRECISION_SUPPORT
{
    D3D12_SHADER_MIN_PRECISION_SUPPORT_NONE = 0,
    D3D12_SHADER_MIN_PRECISION_SUPPORT_10_BIT = 1,
    D3D12_SHADER_MIN_PRECISION_SUPPORT_16_BIT = 2
} D3D12_SHADER_MIN_PRECISION_SUPPORT
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_MIN_PRECISION_SUPPORT_NONE | The driver supports only full 32-bit precision for all shader stages.  |
| D3D12_SHADER_MIN_PRECISION_SUPPORT_10_BIT | The driver supports 10-bit precision.  |
| D3D12_SHADER_MIN_PRECISION_SUPPORT_16_BIT | The driver supports 16-bit precision.  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure.


The returned info just indicates that the graphics hardware can perform HLSL operations at a lower precision than the standard 32-bit float precision, but doesn't guarantee that the graphics hardware will actually run at a lower precision.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
