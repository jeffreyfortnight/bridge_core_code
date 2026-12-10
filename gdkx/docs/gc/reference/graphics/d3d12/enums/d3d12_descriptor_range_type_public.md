---
author: sdgmiller
title: "D3D12_DESCRIPTOR_RANGE_TYPE"
description: "Specifies a range so that, for example, if part of a descriptor table has 100 shader-resource views (SRVs) that range can be declared in one entry rather than 100."
kindex: D3D12_DESCRIPTOR_RANGE_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_descriptor_range_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DESCRIPTOR_RANGE_TYPE


Specifies a range so that, for example, if part of a descriptor table has 100 shader-resource views (SRVs) that range can be declared in one entry rather than 100.



## Syntax

```cpp
typedef enum D3D12_DESCRIPTOR_RANGE_TYPE
{
    D3D12_DESCRIPTOR_RANGE_TYPE_SRV = 0,
    D3D12_DESCRIPTOR_RANGE_TYPE_UAV = 0,
    D3D12_DESCRIPTOR_RANGE_TYPE_CBV = 0,
    D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER = 0
} D3D12_DESCRIPTOR_RANGE_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DESCRIPTOR_RANGE_TYPE_SRV | Specifies a range of SRVs.  |
| D3D12_DESCRIPTOR_RANGE_TYPE_UAV | Specifies a range of unordered-access views (UAVs).  |
| D3D12_DESCRIPTOR_RANGE_TYPE_CBV | Specifies a range of constant-buffer views (CBVs).  |
| D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER | Specifies a range of samplers.  |

## Remarks

This enum is used by the [D3D12_DESCRIPTOR_RANGE](../structs/d3d12_descriptor_range_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
