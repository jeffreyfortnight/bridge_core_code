---
author: sdgmiller
title: "D3D12_ELEMENTS_LAYOUT (Xbox Series consoles)"
description: "Describes how the locations of elements are identified."
kindex: D3D12_ELEMENTS_LAYOUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_elements_layout.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_ELEMENTS_LAYOUT (Xbox Series consoles)  


Describes how the locations of elements are identified.



## Syntax

```cpp
typedef enum D3D12_ELEMENTS_LAYOUT
{
    D3D12_ELEMENTS_LAYOUT_ARRAY = 0,
    D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS = 1
} D3D12_ELEMENTS_LAYOUT
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_ELEMENTS_LAYOUT_ARRAY | For a data set of <i>n</i> elements, the pointer parameter points to the start of <i>n</i> elements in memory.  |
| D3D12_ELEMENTS_LAYOUT_ARRAY_OF_POINTERS | For a data set of <i>n</i> elements, the pointer parameter points to an array of <i>n</i> pointers in memory, each pointing to an individual element of the set.  |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles