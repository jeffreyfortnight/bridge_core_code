---
author: sdgmiller
title: "D3D12_RENDER_TARGET_BLEND_DESC"
description: "Describes the blend state for a render target. (D3D12_RENDER_TARGET_BLEND_DESC)"
kindex: D3D12_RENDER_TARGET_BLEND_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_render_target_blend_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RENDER_TARGET_BLEND_DESC


Describes the blend state for a render target.



## Syntax

```cpp
typedef struct D3D12_RENDER_TARGET_BLEND_DESC
{
    BOOL BlendEnable;
    BOOL LogicOpEnable;
    D3D12_BLEND SrcBlend;
    D3D12_BLEND DestBlend;
    D3D12_BLEND_OP BlendOp;
    D3D12_BLEND SrcBlendAlpha;
    D3D12_BLEND DestBlendAlpha;
    D3D12_BLEND_OP BlendOpAlpha;
    D3D12_LOGIC_OP LogicOp;
    UINT8 RenderTargetWriteMask;
} D3D12_RENDER_TARGET_BLEND_DESC
```

### Members
*BlendEnable*  
Type: BOOL

Specifies whether to enable (or disable) blending. Set to <b>TRUE</b> to enable blending.

> **Note:**  
> It's not valid for *LogicOpEnable* and *BlendEnable* to both be **TRUE**.


*LogicOpEnable*  
Type: BOOL

Specifies whether to enable (or disable) a logical operation. Set to <b>TRUE</b> to enable a logical operation.

> **Note:**  
> It's not valid for *LogicOpEnable* and *BlendEnable* to both be **TRUE**.


*SrcBlend*  
Type: D3D12_BLEND

A [D3D12_BLEND](../enums/d3d12_blend_public.md)-typed value that specifies the operation to perform on the RGB value that the pixel shader outputs. The <b>BlendOp</b> member defines how to combine the <b>SrcBlend</b> and <b>DestBlend</b> operations.


*DestBlend*  
Type: D3D12_BLEND

A [D3D12_BLEND](../enums/d3d12_blend_public.md)-typed value that specifies the operation to perform on the current RGB value in the render target. The <b>BlendOp</b> member defines how to combine the <b>SrcBlend</b> and <b>DestBlend</b> operations.


*BlendOp*  
Type: D3D12_BLEND_OP

A [D3D12_BLEND_OP](../enums/d3d12_blend_op_public.md)-typed value that defines how to combine the <b>SrcBlend</b> and <b>DestBlend</b> operations.


*SrcBlendAlpha*  
Type: D3D12_BLEND

A [D3D12_BLEND](../enums/d3d12_blend_public.md)-typed value that specifies the operation to perform on the alpha value that the pixel shader outputs. Blend options that end in _COLOR are not allowed. The <b>BlendOpAlpha</b> member defines how to combine the <b>SrcBlendAlpha</b> and <b>DestBlendAlpha</b> operations.


*DestBlendAlpha*  
Type: D3D12_BLEND

A [D3D12_BLEND](../enums/d3d12_blend_public.md)-typed value that specifies the operation to perform on the current alpha value in the render target. Blend options that end in _COLOR are not allowed. The <b>BlendOpAlpha</b> member defines how to combine the <b>SrcBlendAlpha</b> and <b>DestBlendAlpha</b> operations.


*BlendOpAlpha*  
Type: D3D12_BLEND_OP

A [D3D12_BLEND_OP](../enums/d3d12_blend_op_public.md)-typed value that defines how to combine the <b>SrcBlendAlpha</b> and <b>DestBlendAlpha</b> operations.


*LogicOp*  
Type: D3D12_LOGIC_OP

A [D3D12_LOGIC_OP](../enums/d3d12_logic_op_public.md)-typed value that specifies the logical operation to configure for the render target.


*RenderTargetWriteMask*  
Type: UINT8

A combination of [D3D12_COLOR_WRITE_ENABLE](../enums/d3d12_color_write_enable_public.md)-typed values that are combined by using a bitwise OR operation. The resulting value specifies a write mask.


## Remarks

> **Note:**  
> It's not valid for *LogicOpEnable* and *BlendEnable* to both be **TRUE**.

You specify an array of <b>D3D12_RENDER_TARGET_BLEND_DESC</b> structures in the <b>RenderTarget</b> member of the [D3D12_BLEND_DESC](./d3d12_blend_desc_public.md) structure to describe the blend states for render targets; you can bind up to eight render targets to the [output-merger stage](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage) at one time.

For info about how blending is done, see the [output-merger stage](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage).

Here are the default values for blend state.

<table>
<tr>
<th>State</th>
<th>Default Value</th>
</tr>
<tr>
<td>BlendEnable</td>
<td>FALSE</td>
</tr>
<tr>
<td>LogicOpEnable</td>
<td>FALSE</td>
</tr>
<tr>
<td>SrcBlend</td>
<td>D3D12_BLEND_ONE</td>
</tr>
<tr>
<td>DestBlend</td>
<td>D3D12_BLEND_ZERO</td>
</tr>
<tr>
<td>BlendOp</td>
<td>D3D12_BLEND_OP_ADD</td>
</tr>
<tr>
<td>SrcBlendAlpha</td>
<td>D3D12_BLEND_ONE</td>
</tr>
<tr>
<td>DestBlendAlpha</td>
<td>D3D12_BLEND_ZERO</td>
</tr>
<tr>
<td>BlendOpAlpha</td>
<td>D3D12_BLEND_OP_ADD</td>
</tr>
<tr>
<td>LogicOp</td>
<td>D3D12_LOGIC_OP_NOOP</td>
</tr>
<tr>
<td>RenderTargetWriteMask</td>
<td>D3D12_COLOR_WRITE_ENABLE_ALL</td>
</tr>
</table>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

