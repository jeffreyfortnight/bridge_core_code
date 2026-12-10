---
author: sdgmiller
title: "D3D12_RESIDENCY_PRIORITY"
description: "Specifies broad residency priority buckets useful for quickly establishing an application priority scheme."
kindex: D3D12_RESIDENCY_PRIORITY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_residency_priority.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RESIDENCY_PRIORITY


Specifies broad residency priority buckets useful for quickly establishing an application priority scheme.

Applications can assign priority values other than the five values present in this enumeration.



## Syntax

```cpp
typedef enum D3D12_RESIDENCY_PRIORITY
{
    D3D12_RESIDENCY_PRIORITY_MINIMUM = 671088640,
    D3D12_RESIDENCY_PRIORITY_LOW = 1342177280,
    D3D12_RESIDENCY_PRIORITY_NORMAL = 2013265920,
    D3D12_RESIDENCY_PRIORITY_HIGH = -1610547200,
    D3D12_RESIDENCY_PRIORITY_MAXIMUM = -939524096
} D3D12_RESIDENCY_PRIORITY
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RESIDENCY_PRIORITY_MINIMUM | Indicates a minimum priority.  |
| D3D12_RESIDENCY_PRIORITY_LOW | Indicates a low priority.  |
| D3D12_RESIDENCY_PRIORITY_NORMAL | Indicates a normal, medium, priority.  |
| D3D12_RESIDENCY_PRIORITY_HIGH | Indicates a high priority. Applications are discouraged from using priories greater than this. For more information see [ID3D12Device1::SetResidencyPriority](../interfaces/id3d12device1/methods/id3d12device1_setresidencypriority_public.md).  |
| D3D12_RESIDENCY_PRIORITY_MAXIMUM | Indicates a maximum priority. Applications are discouraged from using priorities greater than this; <b>D3D12_RESIDENCY_PRIORITY_MAXIMUM</b> is not guaranteed to be available. For more information see [ID3D12Device1::SetResidencyPriority](../interfaces/id3d12device1/methods/id3d12device1_setresidencypriority_public.md)  |

## Remarks

This enum is used by the [SetResidencyPriority](../interfaces/id3d12device1/methods/id3d12device1_setresidencypriority_public.md) method.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
