---
author: sdgmiller
title: "D3D12_LOGIC_OP"
description: "Specifies logical operations to configure for a render target. (D3D12_LOGIC_OP)"
kindex: D3D12_LOGIC_OP
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_logic_op.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_LOGIC_OP


Defines constants that specify logical operations to configure for a render target.



## Syntax

```cpp
typedef enum D3D12_LOGIC_OP
{
    D3D12_LOGIC_OP_CLEAR = 0,
    D3D12_LOGIC_OP_SET = 0,
    D3D12_LOGIC_OP_COPY = 0,
    D3D12_LOGIC_OP_COPY_INVERTED = 0,
    D3D12_LOGIC_OP_NOOP = 0,
    D3D12_LOGIC_OP_INVERT = 0,
    D3D12_LOGIC_OP_AND = 0,
    D3D12_LOGIC_OP_NAND = 0,
    D3D12_LOGIC_OP_OR = 0,
    D3D12_LOGIC_OP_NOR = 0,
    D3D12_LOGIC_OP_XOR = 0,
    D3D12_LOGIC_OP_EQUIV = 0,
    D3D12_LOGIC_OP_AND_REVERSE = 0,
    D3D12_LOGIC_OP_AND_INVERTED = 0,
    D3D12_LOGIC_OP_OR_REVERSE = 0,
    D3D12_LOGIC_OP_OR_INVERTED = 0
} D3D12_LOGIC_OP
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_LOGIC_OP_CLEAR | Clears the render target (`0`).  |
| D3D12_LOGIC_OP_SET | Sets the render target ( `1`).  |
| D3D12_LOGIC_OP_COPY | Copys the render target (`s` source from Pixel Shader output).  |
| D3D12_LOGIC_OP_COPY_INVERTED | Performs an inverted-copy of the render target (`~s`).  |
| D3D12_LOGIC_OP_NOOP | No operation is performed on the render target (`d` destination in the Render Target View).  |
| D3D12_LOGIC_OP_INVERT | Inverts the render target (`~d`).  |
| D3D12_LOGIC_OP_AND | Performs a logical AND operation on the render target (`s & d`).  |
| D3D12_LOGIC_OP_NAND | Performs a logical NAND operation on the render target (`~(s & d)`).  |
| D3D12_LOGIC_OP_OR | Performs a logical OR operation on the render target (`s | d`).  |
| D3D12_LOGIC_OP_NOR | Performs a logical NOR operation on the render target (`~(s | d)`).  |
| D3D12_LOGIC_OP_XOR | Performs a logical XOR operation on the render target (`s ^ d`).  |
| D3D12_LOGIC_OP_EQUIV | Performs a logical equal operation on the render target (`~(s ^ d)`).  |
| D3D12_LOGIC_OP_AND_REVERSE | Performs a logical AND and reverse operation on the render target (`s & ~d`).  |
| D3D12_LOGIC_OP_AND_INVERTED | Performs a logical AND and invert operation on the render target (`~s & d`).  |
| D3D12_LOGIC_OP_OR_REVERSE | Performs a logical OR and reverse operation on the render target (`s | ~d`).  |
| D3D12_LOGIC_OP_OR_INVERTED | Performs a logical OR and invert operation on the render target (`~s | d`).  |

## Remarks

This enum is used by the [D3D12_RENDER_TARGET_BLEND_DESC](../structs/d3d12_render_target_blend_desc_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
