---
author: sdgmiller
title: "D3D12_TEX2DMS_DSV"
description: "Describes the subresource from a multi sampled 2D texture that is accessible to a depth-stencil view."
kindex: D3D12_TEX2DMS_DSV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2dms_dsv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2DMS_DSV


Describes the subresource from a multi sampled 2D texture that is accessible to a depth-stencil view.



## Syntax

```cpp
typedef struct D3D12_TEX2DMS_DSV
{
    UINT UnusedField_NothingToDefine;
} D3D12_TEX2DMS_DSV
```

### Members
*UnusedField_NothingToDefine*  
Type: UINT

Unused.


## Remarks

This structure is a member of the [D3D12_DEPTH_STENCIL_VIEW_DESC](./d3d12_depth_stencil_view_desc_public.md) structure.

Because a multi sampled 2D texture contains a single subresource, there is nothing to specify in <b>D3D12_TEX2DMS_DSV</b>. Consequently, <b>UnusedField_NothingToDefine</b> is included so that this structure will compile in C.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

