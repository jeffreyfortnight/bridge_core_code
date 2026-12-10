---
author: sdgmiller
title: "D3D12_DEPTH_STENCILOP_DESC"
description: "Describes stencil operations that can be performed based on the results of stencil test."
kindex: D3D12_DEPTH_STENCILOP_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_depth_stencilop_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEPTH_STENCILOP_DESC


Describes stencil operations that can be performed based on the results of stencil test.



## Syntax

```cpp
typedef struct D3D12_DEPTH_STENCILOP_DESC
{
    D3D12_STENCIL_OP StencilFailOp;
    D3D12_STENCIL_OP StencilDepthFailOp;
    D3D12_STENCIL_OP StencilPassOp;
    D3D12_COMPARISON_FUNC StencilFunc;
} D3D12_DEPTH_STENCILOP_DESC
```

### Members
*StencilFailOp*  
Type: D3D12_STENCIL_OP

A [D3D12_STENCIL_OP](../../d3d12_x/enums/d3d12_stencil_op.md)-typed value that identifies the stencil operation to perform when stencil testing fails.


*StencilDepthFailOp*  
Type: D3D12_STENCIL_OP

A [D3D12_STENCIL_OP](../../d3d12_x/enums/d3d12_stencil_op.md)-typed value that identifies the stencil operation to perform when stencil testing passes and depth testing fails.


*StencilPassOp*  
Type: D3D12_STENCIL_OP

A [D3D12_STENCIL_OP](../../d3d12_x/enums/d3d12_stencil_op.md)-typed value that identifies the stencil operation to perform when stencil testing and depth testing both pass.


*StencilFunc*  
Type: D3D12_COMPARISON_FUNC

A [D3D12_COMPARISON_FUNC](../enums/d3d12_comparison_func_public.md)-typed value that identifies the function that compares stencil data against existing stencil data.


## Remarks

All stencil operations are specified as a [D3D12_STENCIL_OP](../../d3d12_x/enums/d3d12_stencil_op.md)-typed value. Each stencil operation can be set differently based on the outcome of the stencil test, which is referred to as <b>StencilFunc</b>, in the stencil test portion of depth-stencil testing.

Members of [D3D12_DEPTH_STENCIL_DESC](./d3d12_depth_stencil_desc_public.md) have this structure for their data type.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

