---
author: sdgmiller
title: "D3D12_TEXTURE_COPY_TYPE"
description: "Specifies what type of texture copy is to take place."
kindex: D3D12_TEXTURE_COPY_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_texture_copy_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEXTURE_COPY_TYPE


Specifies what type of texture copy is to take place.



## Syntax

```cpp
typedef enum D3D12_TEXTURE_COPY_TYPE
{
    D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX = 0,
    D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT = 1
} D3D12_TEXTURE_COPY_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX | Indicates a subresource, identified by an index, is to be copied.  |
| D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT | Indicates a place footprint, identified by a [D3D12_PLACED_SUBRESOURCE_FOOTPRINT](../structs/d3d12_placed_subresource_footprint_public.md) structure, is to be copied.  |

## Remarks

This enum is used by the [D3D12_TEXTURE_COPY_LOCATION](../structs/d3d12_texture_copy_location_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
