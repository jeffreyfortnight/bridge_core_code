---
author: sdgmiller
title: "D3D12_FORMAT_SUPPORT2"
description: "Specifies which unordered resource options are supported for a provided format."
kindex: D3D12_FORMAT_SUPPORT2
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_format_support2.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FORMAT_SUPPORT2


Specifies which unordered resource options are supported for a provided format.



## Syntax

```cpp
typedef enum D3D12_FORMAT_SUPPORT2
{
    D3D12_FORMAT_SUPPORT2_NONE = 0,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_ADD = 1,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_BITWISE_OPS = 2,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_COMPARE_STORE_OR_COMPARE_EXCHANGE = 4,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_EXCHANGE = 8,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_SIGNED_MIN_OR_MAX = 16,
    D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_UNSIGNED_MIN_OR_MAX = 32,
    D3D12_FORMAT_SUPPORT2_UAV_TYPED_LOAD = 64,
    D3D12_FORMAT_SUPPORT2_UAV_TYPED_STORE = 128,
    D3D12_FORMAT_SUPPORT2_OUTPUT_MERGER_LOGIC_OP = 256,
    D3D12_FORMAT_SUPPORT2_TILED = 512,
    D3D12_FORMAT_SUPPORT2_MULTIPLANE_OVERLAY = 16384
} D3D12_FORMAT_SUPPORT2
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_FORMAT_SUPPORT2_NONE | No unordered resource options are supported.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_ADD | Format supports atomic add.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_BITWISE_OPS | Format supports atomic bitwise operations.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_COMPARE_STORE_OR_COMPARE_EXCHANGE | Format supports atomic compare with store or exchange.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_EXCHANGE | Format supports atomic exchange.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_SIGNED_MIN_OR_MAX | Format supports atomic min and max.  |
| D3D12_FORMAT_SUPPORT2_UAV_ATOMIC_UNSIGNED_MIN_OR_MAX | Format supports atomic unsigned min and max.  |
| D3D12_FORMAT_SUPPORT2_UAV_TYPED_LOAD | Format supports a typed load.  |
| D3D12_FORMAT_SUPPORT2_UAV_TYPED_STORE | Format supports a typed store.  |
| D3D12_FORMAT_SUPPORT2_OUTPUT_MERGER_LOGIC_OP | Format supports logic operations in blend state.  |
| D3D12_FORMAT_SUPPORT2_TILED | Format supports tiled resources. Refer to [Volume Tiled Resources](https://learn.microsoft.com/windows/desktop/direct3d12/volume-tiled-resources).  |
| D3D12_FORMAT_SUPPORT2_MULTIPLANE_OVERLAY | Format supports multi-plane overlays.  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_FORMAT_SUPPORT](../structs/d3d12_feature_data_format_support_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
