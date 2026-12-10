---
author: sdgmiller
title: "D3D12_CPU_PAGE_PROPERTY"
description: "Specifies the CPU-page properties for the heap."
kindex: D3D12_CPU_PAGE_PROPERTY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_cpu_page_property.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CPU_PAGE_PROPERTY


Specifies the CPU-page properties for the heap.



## Syntax

```cpp
typedef enum D3D12_CPU_PAGE_PROPERTY
{
    D3D12_CPU_PAGE_PROPERTY_UNKNOWN = 0,
    D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE = 1,
    D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE = 2,
    D3D12_CPU_PAGE_PROPERTY_WRITE_BACK = 3
} D3D12_CPU_PAGE_PROPERTY
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CPU_PAGE_PROPERTY_UNKNOWN | The CPU-page property is unknown.  |
| D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE | The CPU cannot access the heap, therefore no page properties are available.  |
| D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE | The CPU-page property is write-combined.  |
| D3D12_CPU_PAGE_PROPERTY_WRITE_BACK | The CPU-page property is write-back.  |

## Remarks

This enum is used by the [D3D12_HEAP_PROPERTIES](../structs/d3d12_heap_properties_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
