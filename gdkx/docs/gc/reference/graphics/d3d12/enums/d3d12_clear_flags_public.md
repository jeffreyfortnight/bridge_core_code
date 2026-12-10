---
author: sdgmiller
title: "D3D12_CLEAR_FLAGS"
description: "Specifies what to clear from the depth stencil view."
kindex: D3D12_CLEAR_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_clear_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_CLEAR_FLAGS


Specifies what to clear from the depth stencil view.



## Syntax

```cpp
typedef enum D3D12_CLEAR_FLAGS
{
    D3D12_CLEAR_FLAG_DEPTH = 1,
    D3D12_CLEAR_FLAG_STENCIL = 2
} D3D12_CLEAR_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_CLEAR_FLAG_DEPTH | Indicates the depth buffer should be cleared.  |
| D3D12_CLEAR_FLAG_STENCIL | Indicates the stencil buffer should be cleared.  |

## Remarks

This enum is used by [ID3D12GraphicsCommandList::ClearDepthStencilView](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_cleardepthstencilview_public.md).
The flags can be combined to clear all.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
