---
author: sdgmiller
title: "D3D12_COLOR_WRITE_ENABLE"
description: "Identifies which components of each pixel of a render target are writable during blending."
kindex: D3D12_COLOR_WRITE_ENABLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_color_write_enable.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_COLOR_WRITE_ENABLE


Identifies which components of each pixel of a render target are writable during blending.



## Syntax

```cpp
typedef enum D3D12_COLOR_WRITE_ENABLE
{
    D3D12_COLOR_WRITE_ENABLE_RED = 1,
    D3D12_COLOR_WRITE_ENABLE_GREEN = 2,
    D3D12_COLOR_WRITE_ENABLE_BLUE = 4,
    D3D12_COLOR_WRITE_ENABLE_ALPHA = 8,
    D3D12_COLOR_WRITE_ENABLE_ALL = 0
} D3D12_COLOR_WRITE_ENABLE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_COLOR_WRITE_ENABLE_RED | Allow data to be stored in the red component.  |
| D3D12_COLOR_WRITE_ENABLE_GREEN | Allow data to be stored in the green component.  |
| D3D12_COLOR_WRITE_ENABLE_BLUE | Allow data to be stored in the blue component.  |
| D3D12_COLOR_WRITE_ENABLE_ALPHA | Allow data to be stored in the alpha component.  |
| D3D12_COLOR_WRITE_ENABLE_ALL | Allow data to be stored in all components.  |

## Remarks

This enum is used by the [D3D12_RENDER_TARGET_BLEND_DESC](../structs/d3d12_render_target_blend_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_BLEND_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-blend-desc)



[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
