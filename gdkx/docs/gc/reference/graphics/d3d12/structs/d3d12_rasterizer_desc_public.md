---
author: sdgmiller
title: "D3D12_RASTERIZER_DESC"
description: "Describes rasterizer state. (D3D12_RASTERIZER_DESC)"
kindex: D3D12_RASTERIZER_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 6e8a80dc66aed48774cc048748d65fed7391f5a5
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_rasterizer_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RASTERIZER_DESC


Describes rasterizer state.



## Syntax

```cpp
typedef struct D3D12_RASTERIZER_DESC
{
    D3D12_FILL_MODE FillMode;
    D3D12_CULL_MODE CullMode;
    BOOL FrontCounterClockwise;
    INT DepthBias;
    FLOAT DepthBiasClamp;
    FLOAT SlopeScaledDepthBias;
    BOOL DepthClipEnable;
    BOOL MultisampleEnable;
    BOOL AntialiasedLineEnable;
    UINT ForcedSampleCount;
    D3D12_CONSERVATIVE_RASTERIZATION_MODE ConservativeRaster;
} D3D12_RASTERIZER_DESC
```

### Members
*FillMode*  
Type: D3D12_FILL_MODE

A [D3D12_FILL_MODE](../enums/d3d12_fill_mode_public.md)-typed value that specifies the fill mode to use when rendering.


*CullMode*  
Type: D3D12_CULL_MODE

A [D3D12_CULL_MODE](../enums/d3d12_cull_mode_public.md)-typed value that specifies that triangles facing the specified direction are not drawn.


*FrontCounterClockwise*  
Type: BOOL

Determines if a triangle is front- or back-facing. If this member is <b>TRUE</b>, a triangle will be considered front-facing if its vertices are counter-clockwise on the render target and considered back-facing if they are clockwise. If this parameter is <b>FALSE</b>, the opposite is true.


*DepthBias*  
Type: INT

Depth value added to a given pixel. For info about depth bias, see [Depth Bias](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage-depth-bias).


*DepthBiasClamp*  
Type: FLOAT

Maximum depth bias of a pixel. For info about depth bias, see [Depth Bias](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage-depth-bias).


*SlopeScaledDepthBias*  
Type: FLOAT

Scalar on a given pixel's slope. For info about depth bias, see [Depth Bias](https://learn.microsoft.com/windows/desktop/direct3d11/d3d10-graphics-programming-guide-output-merger-stage-depth-bias).


*DepthClipEnable*  
Type: BOOL

Specifies whether to enable clipping based on distance.


The hardware always performs x and y clipping of rasterized coordinates. When <b>DepthClipEnable</b> is set to the default-<b>TRUE</b>, the hardware also clips the z value (that is, the hardware performs the last step of the following algorithm).



``` syntax

0 < w
-w <= x <= w (or arbitrarily wider range if implementation uses a guard band to reduce clipping burden)
-w <= y <= w (or arbitrarily wider range if implementation uses a guard band to reduce clipping burden)
0 <= z <= w

```

When you set <b>DepthClipEnable</b> to <b>FALSE</b>, the hardware skips the z clipping (that is, the last step in the preceding algorithm). However, the hardware still performs the "0 &lt; w" clipping. When z clipping is disabled, improper depth ordering at the pixel level might result. However, when z clipping is disabled, stencil shadow implementations are simplified. In other words, you can avoid complex special-case handling for geometry that goes beyond the back clipping plane.


*MultisampleEnable*  
Type: BOOL

Specifies whether to use the quadrilateral or alpha line anti-aliasing algorithm on multisample antialiasing (MSAA) render targets. Set to <b>TRUE</b> to use the quadrilateral line anti-aliasing algorithm and to <b>FALSE</b> to use the alpha line anti-aliasing algorithm. For more info about this member, see Remarks.


*AntialiasedLineEnable*  
Type: BOOL

Specifies whether to enable line antialiasing; only applies if doing line drawing and <b>MultisampleEnable</b> is <b>FALSE</b>. For more info about this member, see Remarks.


*ForcedSampleCount*  
Type: UINT

The sample count that is forced while UAV rendering or rasterizing. Valid values are 0, 1, 4, 8, and optionally 16. 0 indicates that the sample count is not forced.

<div class="alert"><b>Note</b>  If you want to render with <b>ForcedSampleCount</b> set to 1 or greater, you must follow these guidelines:

<ul>
<li>Don't bind depth-stencil views.</li>
<li>Disable depth testing.</li>
<li>Ensure the shader doesn't output depth.</li>
<li>If you have any render-target views bound ([D3D12_DESCRIPTOR_HEAP_TYPE_RTV](../enums/d3d12_descriptor_heap_type_public.md)) and <b>ForcedSampleCount</b> is greater than 1, ensure that every render target has only a single sample.</li>
<li>Don't operate the shader at sample frequency. Therefore, [ID3D12ShaderReflection::IsSampleFrequencyShader](https://learn.microsoft.com/windows/win32/api/d3d12shader/nf-d3d12shader-id3d12shaderreflection-issamplefrequencyshader) returns <b>FALSE</b>.</li>
</ul>Otherwise, rendering behavior is undefined.</div>
<div></div>


*ConservativeRaster*  
Type: D3D12_CONSERVATIVE_RASTERIZATION_MODE

A [D3D12_CONSERVATIVE_RASTERIZATION_MODE](../enums/d3d12_conservative_rasterization_mode_public.md)-typed value that identifies whether conservative rasterization is on or off.


## Remarks

A [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) contains a rasterizer-state structure.


Rasterizer state defines the behavior of the rasterizer stage.


If you do not specify some rasterizer state,  the Direct3D runtime uses the following default values for rasterizer state.


<table>
<tr>
<th>State</th>
<th>Default Value</th>
</tr>
<tr>
<td><b>FillMode</b></td>
<td>D3D12_FILL_MODE_SOLID</td>
</tr>
<tr>
<td><b>CullMode</b></td>
<td>D3D12_CULL_MODE_BACK</td>
</tr>
<tr>
<td><b>FrontCounterClockwise</b></td>
<td><b>FALSE</b></td>
</tr>
<tr>
<td><b>DepthBias</b></td>
<td>0</td>
</tr>
<tr>
<td><b>DepthBiasClamp</b></td>
<td>0.0f</td>
</tr>
<tr>
<td><b>SlopeScaledDepthBias</b></td>
<td>0.0f</td>
</tr>
<tr>
<td><b>DepthClipEnable</b></td>
<td><b>TRUE</b></td>
</tr>
<tr>
<td><b>MultisampleEnable</b></td>
<td><b>FALSE</b></td>
</tr>
<tr>
<td><b>AntialiasedLineEnable</b></td>
<td><b>FALSE</b></td>
</tr>
<tr>
<td><b>ForcedSampleCount</b></td>
<td>0</td>
</tr>
<tr>
<td><b>ConservativeRaster</b></td>
<td><b>D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF</b></td>
</tr>
</table>

<div class="alert"><b>Note</b>  For [feature levels](https://learn.microsoft.com/windows/desktop/direct3d11/overviews-direct3d-11-devices-downlevel-intro) 9.1, 9.2, 9.3, and 10.0, if you set <b>MultisampleEnable</b> to <b>FALSE</b>, the runtime renders all points, lines, and triangles without anti-aliasing even for render targets with a sample count greater than 1. For feature levels 10.1 and higher, the setting of <b>MultisampleEnable</b> has no effect on points and triangles with regard to MSAA and impacts only the selection of the line-rendering algorithm as shown in this table:</div>
<div> </div>

<table>
<tr>
<th>Line-rendering algorithm</th>
<th><b>MultisampleEnable</b></th>
<th><b>AntialiasedLineEnable</b></th>
</tr>
<tr>
<td>Aliased</td>
<td><b>FALSE</b></td>
<td><b>FALSE</b></td>
</tr>
<tr>
<td>Alpha antialiased</td>
<td><b>FALSE</b></td>
<td><b>TRUE</b></td>
</tr>
<tr>
<td>Quadrilateral</td>
<td><b>TRUE</b></td>
<td><b>FALSE</b></td>
</tr>
<tr>
<td>Quadrilateral</td>
<td><b>TRUE</b></td>
<td><b>TRUE</b></td>
</tr>
</table>




The settings of the <b>MultisampleEnable</b> and <b>AntialiasedLineEnable</b> members apply only to multisample antialiasing (MSAA) render targets (that is, render targets with sample counts greater than 1). Because of the differences in [feature-level](https://learn.microsoft.com/windows/win32/direct3d12/hardware-feature-levels) behavior and as long as you aren't performing any line drawing or don't mind that lines render as quadrilaterals, we recommend that you always set <b>MultisampleEnable</b> to <b>TRUE</b> whenever you render on MSAA render targets.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_RASTERIZER_DESC](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-rasterizer-desc)



[Conservative Rasterization](https://learn.microsoft.com/windows/desktop/direct3d12/conservative-rasterization)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[Rasterizer Ordered Views](https://learn.microsoft.com/windows/desktop/direct3d12/rasterizer-order-views)
