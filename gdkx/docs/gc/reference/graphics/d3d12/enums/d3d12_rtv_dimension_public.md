---
author: sdgmiller
title: "D3D12_RTV_DIMENSION"
description: "Identifies the type of resource to view as a render target."
kindex: D3D12_RTV_DIMENSION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_rtv_dimension.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RTV_DIMENSION


Identifies the type of resource to view as a render target.



## Syntax

```cpp
typedef enum D3D12_RTV_DIMENSION
{
    D3D12_RTV_DIMENSION_UNKNOWN = 0,
    D3D12_RTV_DIMENSION_BUFFER = 1,
    D3D12_RTV_DIMENSION_TEXTURE1D = 2,
    D3D12_RTV_DIMENSION_TEXTURE1DARRAY = 3,
    D3D12_RTV_DIMENSION_TEXTURE2D = 4,
    D3D12_RTV_DIMENSION_TEXTURE2DARRAY = 5,
    D3D12_RTV_DIMENSION_TEXTURE2DMS = 6,
    D3D12_RTV_DIMENSION_TEXTURE2DMSARRAY = 7,
    D3D12_RTV_DIMENSION_TEXTURE3D = 8
} D3D12_RTV_DIMENSION
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RTV_DIMENSION_UNKNOWN | Do not use this value, as it will cause [ID3D12Device::CreateRenderTargetView](../interfaces/id3d12device/methods/id3d12device_createrendertargetview_public.md) to fail.  |
| D3D12_RTV_DIMENSION_BUFFER | The resource will be accessed as a buffer.  |
| D3D12_RTV_DIMENSION_TEXTURE1D | The resource will be accessed as a 1D texture.  |
| D3D12_RTV_DIMENSION_TEXTURE1DARRAY | The resource will be accessed as an array of 1D textures.  |
| D3D12_RTV_DIMENSION_TEXTURE2D | The resource will be accessed as a 2D texture.  |
| D3D12_RTV_DIMENSION_TEXTURE2DARRAY | The resource will be accessed as an array of 2D textures.  |
| D3D12_RTV_DIMENSION_TEXTURE2DMS | The resource will be accessed as a 2D texture with multisampling.  |
| D3D12_RTV_DIMENSION_TEXTURE2DMSARRAY | The resource will be accessed as an array of 2D textures with multisampling.  |
| D3D12_RTV_DIMENSION_TEXTURE3D | The resource will be accessed as a 3D texture.  |

## Remarks

Specify one of the values in this enumeration in the <b>ViewDimension</b> member of a [D3D12_RENDER_TARGET_VIEW_DESC](../structs/d3d12_render_target_view_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
