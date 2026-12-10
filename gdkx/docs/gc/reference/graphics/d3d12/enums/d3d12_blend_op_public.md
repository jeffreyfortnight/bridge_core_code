---
author: sdgmiller
title: "D3D12_BLEND_OP"
description: "Specifies RGB or alpha blending operations."
kindex: D3D12_BLEND_OP
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_blend_op.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_BLEND_OP


Specifies RGB or alpha blending operations.



## Syntax

```cpp
typedef enum D3D12_BLEND_OP
{
    D3D12_BLEND_OP_ADD = 1,
    D3D12_BLEND_OP_SUBTRACT = 2,
    D3D12_BLEND_OP_REV_SUBTRACT = 3,
    D3D12_BLEND_OP_MIN = 4,
    D3D12_BLEND_OP_MAX = 5
} D3D12_BLEND_OP
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_BLEND_OP_ADD | Add source 1 and source 2.  |
| D3D12_BLEND_OP_SUBTRACT | Subtract source 1 from source 2.  |
| D3D12_BLEND_OP_REV_SUBTRACT | Subtract source 2 from source 1.  |
| D3D12_BLEND_OP_MIN | Find the minimum of source 1 and source 2.  |
| D3D12_BLEND_OP_MAX | Find the maximum of source 1 and source 2.  |

## Remarks

The runtime implements RGB blending and alpha blending separately. Therefore, blend state requires separate blend operations for RGB data and alpha data. These blend operations are specified in a [D3D12_RENDER_TARGET_BLEND_DESC](../structs/d3d12_render_target_blend_desc_public.md) structure. The two sources â€”source 1 and source 2â€” are shown in the [blending block diagram](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage).

Blend state is used by the [output-merger stage](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage) to determine how to blend together two RGB pixel values and two alpha values. The two RGB pixel values and two alpha values are the RGB pixel value and alpha value that the pixel shader outputs and the RGB pixel value and alpha value already in the output render target. The [D3D12_BLEND](./d3d12_blend_public.md) value controls the data source that the blending stage uses to modulate values for the pixel shader, render target, or both. The <b>D3D12_BLEND_OP</b> value controls how the blending stage mathematically combines these modulated values.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)

