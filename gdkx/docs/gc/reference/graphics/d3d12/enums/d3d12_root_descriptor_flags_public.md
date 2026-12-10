---
author: sdgmiller
title: "D3D12_ROOT_DESCRIPTOR_FLAGS"
description: "Specifies the volatility of the data referenced by descriptors in a Root Signature 1.1 description, which can enable some driver optimizations."
kindex: D3D12_ROOT_DESCRIPTOR_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_root_descriptor_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ROOT_DESCRIPTOR_FLAGS


Specifies the volatility of the data referenced by descriptors in a Root Signature 1.1 description, which can enable some driver optimizations.



## Syntax

```cpp
typedef enum D3D12_ROOT_DESCRIPTOR_FLAGS
{
    D3D12_ROOT_DESCRIPTOR_FLAG_NONE = 0,
    D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE = 2,
    D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC_WHILE_SET_AT_EXECUTE = 4,
    D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC = 8
} D3D12_ROOT_DESCRIPTOR_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_ROOT_DESCRIPTOR_FLAG_NONE | Default assumptions are made for data (for SRV/CBV: DATA_STATIC_WHILE_SET_AT_EXECUTE, and for UAV: DATA_VOLATILE).  |
| D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE | Data is volatile. Equivalent to Root Signature Version 1.0.  |
| D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC_WHILE_SET_AT_EXECUTE | Data is static while set at execute.  |
| D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC | Data is static. The best potential for driver optimization.  |

## Remarks

This enum is used by the [D3D12_ROOT_DESCRIPTOR1](../structs/d3d12_root_descriptor1_public.md) structure.

To specify the volatility of both descriptors and data, refer to [D3D12_DESCRIPTOR_RANGE_FLAGS](./d3d12_descriptor_range_flags_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[Root Signature Version 1.1](https://learn.microsoft.com/windows/desktop/direct3d12/root-signature-version-1-1)

