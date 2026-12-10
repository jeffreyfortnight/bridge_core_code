---
author: sdgmiller
title: "D3D12_FILTER_REDUCTION_TYPE"
description: "Specifies the type of filter reduction."
kindex: D3D12_FILTER_REDUCTION_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_filter_reduction_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FILTER_REDUCTION_TYPE


Specifies the type of filter reduction.



## Syntax

```cpp
typedef enum D3D12_FILTER_REDUCTION_TYPE
{
    D3D12_FILTER_REDUCTION_TYPE_STANDARD = 0,
    D3D12_FILTER_REDUCTION_TYPE_COMPARISON = 1,
    D3D12_FILTER_REDUCTION_TYPE_MINIMUM = 2,
    D3D12_FILTER_REDUCTION_TYPE_MAXIMUM = 3
} D3D12_FILTER_REDUCTION_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FILTER_REDUCTION_TYPE_STANDARD | The filter type is standard.  |
| D3D12_FILTER_REDUCTION_TYPE_COMPARISON | The filter type is comparison.  |
| D3D12_FILTER_REDUCTION_TYPE_MINIMUM | The filter type is minimum.  |
| D3D12_FILTER_REDUCTION_TYPE_MAXIMUM | The filter type is maximum.  |

## Remarks

This enum is used by the [D3D12_SAMPLER_DESC](../structs/d3d12_sampler_desc_public.md) structure. Also, refer to the remarks for [D3D12_FILTER](./d3d12_filter_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)

