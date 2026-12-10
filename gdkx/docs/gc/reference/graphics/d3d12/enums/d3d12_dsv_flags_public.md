---
author: sdgmiller
title: "D3D12_DSV_FLAGS"
description: "Specifies depth-stencil view options."
kindex: D3D12_DSV_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_dsv_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DSV_FLAGS


Specifies depth-stencil view options.



## Syntax

```cpp
typedef enum D3D12_DSV_FLAGS
{
    D3D12_DSV_FLAG_NONE = 0,
    D3D12_DSV_FLAG_READ_ONLY_DEPTH = 1,
    D3D12_DSV_FLAG_READ_ONLY_STENCIL = 2
} D3D12_DSV_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_DSV_FLAG_NONE | Indicates a default view.  |
| D3D12_DSV_FLAG_READ_ONLY_DEPTH | Indicates that depth values are read only.  |
| D3D12_DSV_FLAG_READ_ONLY_STENCIL | Indicates that stencil values are read only.  |

## Remarks

Specify a combination of the values in this enumeration in the <b>Flags</b> member of a [D3D12_DEPTH_STENCIL_VIEW_DESC](../structs/d3d12_depth_stencil_view_desc_public.md) structure.
The values are combined by using a bitwise OR operation.


Limiting a depth-stencil buffer to read-only access allows more than one depth-stencil view to be bound to the pipeline simultaneously, since it is not possible to have read/write conflicts between separate views.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
