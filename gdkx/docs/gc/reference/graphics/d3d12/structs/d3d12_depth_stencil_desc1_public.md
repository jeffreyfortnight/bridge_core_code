---
author: sdgmiller
title: "D3D12_DEPTH_STENCIL_DESC1"
description: "Describes depth-stencil state. (D3D12_DEPTH_STENCIL_DESC1)"
kindex: D3D12_DEPTH_STENCIL_DESC1
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_depth_stencil_desc1.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEPTH_STENCIL_DESC1


Describes depth-stencil state.



## Syntax

```cpp
typedef struct D3D12_DEPTH_STENCIL_DESC1
{
    BOOL DepthEnable;
    D3D12_DEPTH_WRITE_MASK DepthWriteMask;
    D3D12_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask;
    UINT8 StencilWriteMask;
    D3D12_DEPTH_STENCILOP_DESC FrontFace;
    D3D12_DEPTH_STENCILOP_DESC BackFace;
    BOOL DepthBoundsTestEnable;
} D3D12_DEPTH_STENCIL_DESC1
```

### Members
*DepthEnable*  
Type: BOOL

Specifies whether to enable depth testing. Set this member to <b>TRUE</b> to enable depth testing.


*DepthWriteMask*  
Type: D3D12_DEPTH_WRITE_MASK

A [D3D12_DEPTH_WRITE_MASK](../enums/d3d12_depth_write_mask_public.md)-typed value that identifies a portion of the depth-stencil buffer that can be modified by depth data.


*DepthFunc*  
Type: D3D12_COMPARISON_FUNC

A [D3D12_COMPARISON_FUNC](../enums/d3d12_comparison_func_public.md)-typed value that identifies a function that compares depth data against existing depth data.


*StencilEnable*  
Type: BOOL

Specifies whether to enable stencil testing. Set this member to <b>TRUE</b> to enable stencil testing.


*StencilReadMask*  
Type: UINT8

Identify a portion of the depth-stencil buffer for reading stencil data.


*StencilWriteMask*  
Type: UINT8

Identify a portion of the depth-stencil buffer for writing stencil data.


*FrontFace*  
Type: D3D12_DEPTH_STENCILOP_DESC

A [D3D12_DEPTH_STENCILOP_DESC](./d3d12_depth_stencilop_desc_public.md) structure that describes how to use the results of the depth test and the stencil test for pixels whose surface normal is facing towards the camera.


*BackFace*  
Type: D3D12_DEPTH_STENCILOP_DESC

A [D3D12_DEPTH_STENCILOP_DESC](./d3d12_depth_stencilop_desc_public.md) structure that describes how to use the results of the depth test and the stencil test for pixels whose surface normal is facing away from the camera.


*DepthBoundsTestEnable*  
Type: BOOL

TRUE to enable depth-bounds testing; otherwise, FALSE. The default value is FALSE.


## Remarks

A [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) object contains a depth-stencil-state structure that controls how depth-stencil testing is performed by the output-merger stage.

This table shows the default values of depth-stencil states.

<table>
<tr>
<th>State</th>
<th>Default Value</th>
</tr>
<tr>
<td>DepthEnable</td>
<td>TRUE</td>
</tr>
<tr>
<td>DepthWriteMask</td>
<td>D3D12_DEPTH_WRITE_MASK_ALL</td>
</tr>
<tr>
<td>DepthFunc</td>
<td>D3D12_COMPARISON_LESS</td>
</tr>
<tr>
<td>StencilEnable</td>
<td>FALSE</td>
</tr>
<tr>
<td>StencilReadMask</td>
<td>D3D12_DEFAULT_STENCIL_READ_MASK</td>
</tr>
<tr>
<td>StencilWriteMask</td>
<td>D3D12_DEFAULT_STENCIL_WRITE_MASK</td>
</tr>
<tr>
<td>
FrontFace.StencilFunc

and

BackFace.StencilFunc

</td>
<td>D3D12_COMPARISON_ALWAYS</td>
</tr>
<tr>
<td>
FrontFace.StencilDepthFailOp

and

BackFace.StencilDepthFailOp

</td>
<td>D3D12_STENCIL_OP_KEEP</td>
</tr>
<tr>
<td>
FrontFace.StencilPassOp

and

BackFace.StencilPassOp

</td>
<td>D3D12_STENCIL_OP_KEEP</td>
</tr>
<tr>
<td>
FrontFace.StencilFailOp

and

BackFace.StencilFailOp

</td>
<td>D3D12_STENCIL_OP_KEEP</td>
</tr>
<tr>
<td>DepthBoundsTestEnable</td>
<td>FALSE</td>
</tr>
</table>


The formats that support stenciling are DXGI_FORMAT_D24_UNORM_S8_UINT and DXGI_FORMAT_D32_FLOAT_S8X24_UINT.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

