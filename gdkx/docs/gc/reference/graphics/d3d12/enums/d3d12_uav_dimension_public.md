---
author: sdgmiller
title: "D3D12_UAV_DIMENSION"
description: "Identifies unordered-access view options."
kindex: D3D12_UAV_DIMENSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_uav_dimension.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_UAV_DIMENSION


Identifies unordered-access view options.



## Syntax

```cpp
typedef enum D3D12_UAV_DIMENSION
{
    D3D12_UAV_DIMENSION_UNKNOWN = 0,
    D3D12_UAV_DIMENSION_BUFFER = 1,
    D3D12_UAV_DIMENSION_TEXTURE1D = 2,
    D3D12_UAV_DIMENSION_TEXTURE1DARRAY = 3,
    D3D12_UAV_DIMENSION_TEXTURE2D = 4,
    D3D12_UAV_DIMENSION_TEXTURE2DARRAY = 5,
    D3D12_UAV_DIMENSION_TEXTURE3D = 8
} D3D12_UAV_DIMENSION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_UAV_DIMENSION_UNKNOWN | The view type is unknown.  |
| D3D12_UAV_DIMENSION_BUFFER | View the resource as a buffer.  |
| D3D12_UAV_DIMENSION_TEXTURE1D | View the resource as a 1D texture.  |
| D3D12_UAV_DIMENSION_TEXTURE1DARRAY | View the resource as a 1D texture array.  |
| D3D12_UAV_DIMENSION_TEXTURE2D | View the resource as a 2D texture.  |
| D3D12_UAV_DIMENSION_TEXTURE2DARRAY | View the resource as a 2D texture array.  |
| D3D12_UAV_DIMENSION_TEXTURE3D | View the resource as a 3D texture array.  |

## Remarks

Specify one of the values in this enumeration in the <b>ViewDimension</b> member of a [D3D12_UNORDERED_ACCESS_VIEW_DESC](../structs/d3d12_unordered_access_view_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
