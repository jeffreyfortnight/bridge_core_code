---
author: aablackm
title: "PIX Variable Rate Shading"
description: "PIX Variable Rate Shading."
kindex:
- PIX Variable Rate Shading
- PIX VRS
- PIX, VRS
- VRS, PIX
- Variable Rate Shading (PIX)
ms.author: anhwang
ms.topic: article
edited: 01/10/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Variable Rate Shading (VRS)

There are multiple areas in PIX where various state, API, and resource information can be found.

## API calls
As usual, API calls can be found in the Events view.
```
RSSetShadingRateImage(ID3D12Resource *image);
RSSetShadingRate(D3D12_SHADING_RATE baseShadingRate, _In_reads_opt(2) D3D12_SHADING_RATE_COMBINER* combiners);
```

To see arguments to the API call, look at the Event Details view as shown in the following figure.

![PIX Event Details view](pix-vrs-api-event-details.png)

## GPU State

There are several registers that can be viewed to determine the current VRS setup as shown in the following figure.

![PIX GPU State view for Variable Rate Shading](pix-state-vrs.png)

<table>
<tr>
<th>Register</th>
<th>Field</th>
<th>Description</th>
</tr>
<tr>
<td><pre>CB_COLOR0_ATTRIB3
CB_COLOR1_ATTRIB3
CB_COLOR2_ATTRIB3
CB_COLOR3_ATTRIB3
CB_COLOR4_ATTRIB3
CB_COLOR5_ATTRIB3
CB_COLOR6_ATTRIB3
CB_COLOR7_ATTRIB3</pre>
</td>
<td><pre>VRS_RATE_HINT_ENABLE</pre></td>
<td>Enables VRS rate hint write-out to CMask surface of the corresponding render target. Ignored in any CB operation mode other than NORMAL. Ignored in backward compatibility. Precludes CMask fast clear from being used when effectively enabled.</td>
</tr>
<tr>
<td><pre>VGT_DRAW_PAYLOAD_CNTL</pre></td>
<td><pre>EN_VRS_RATE</pre></td>
<td>Enable draw call VRS rate from GE_VRS_RATE.</td>
</tr>
<tr>
<td><pre>GE_VRS_RATE</pre></td>
<td>
<pre>RATE_X
RATE_Y
</pre>
</td>
<td>Variable rate shading x or y rate per-draw.
</td>
</tr>
<tr>
<td><pre>DB_RENDER_OVERRIDE2</pre></td>
<td><pre>FORCE_VRS_RATE_FINE</pre></td>
<td>Forces shading rate to be capped to no coarser than 1x1.</td>
</tr>
<tr>
<td><pre>DB_HTILE_SURFACE</pre></td>
<td><pre>VRS_HTILE_ENCODING</pre></td>
<td>Specifies the VRS rate encoding for HTile.</td>
</tr>
<tr>
<td><pre>DB_SPI_VRS_CENTER_LOCATION</pre></td>
<td>
<pre>CENTER_X_OFFSET_1X1
CENTER_Y_OFFSET_1X1
CENTER_X_OFFSET_2X1
CENTER_Y_OFFSET_2X1
CENTER_X_OFFSET_1X2
CENTER_Y_OFFSET_1X2
CENTER_X_OFFSET_2X2
CENTER_Y_OFFSET_2X2
</pre>
</td>
<td>
X-Offset 1x1: 4-bit signed offset from pixel center in the x-direction for use on 1x1 rate renders.<br/><br/>
Y-Offset 1x1: 4-bit signed offset from pixel center in the y-direction for use on 1x1 rate renders.<br/><br/>
X-Offset 2x1: 4-bit signed offset from the coarse pixel center in the x-direction for use on 2x1 rate renders.<br/><br/>
Y-Offset 2x1: 4-bit signed offset from the coarse pixel center in the y-direction for use on 2x1 rate renders.<br/><br/>
X-Offset 1x2: 4-bit signed offset from the coarse pixel center in the x-direction for use on 1x2 rate renders.<br/><br/>
Y-Offset 1x2: 4-bit signed offset from the coarse pixel center in the y-direction for use on 1x2 rate renders.<br/><br/>
X-Offset 2x2: 4-bit signed offset from pixel center in the x-direction for use on 2x2 rate renders.<br/><br/>
Y-Offset 2x2: 4-bit signed offset from pixel center in the y-direction for use on 2x2 rate renders.<br/><br/>
For all the previously mentioned signed offsets, range is from -8/16 to 7/16.
</td>
</tr>
<tr>
<td><pre>DB_VRS_OVERRIDE_CNTL</pre></td>
<td>
<pre>VRS_OVERRIDE_RATE_COMBINER_MODE
VRS_OVERRIDE_RATE_X
VRS_OVERRIDE_RATE_Y
</pre>
</td>
<td>
Override Combiner Mode: Controls how the override rate modifies the render rate.<br/>
0: No override<br/>
1: Render rate = Override rate<br/>
2: Render rate = min(Render rate, Override rate)<br/>
3: Render rate = max(Render rate, Override rate)<br/>
4: Render rate = saturate(Render rate + Override rate)<br/><br/>

Override Rate X: The x-direction VRS shading rate for the override stage. Encoded as 2-bit two's complement.<br/><br/>
Override Rate Y: The y-direction VRS shading rate for the override stage. Encoded as 2-bit two's complement.
</td>
</tr>
<tr>
<td><pre>PA_CL_VS_OUT_CNTL</pre></td>
<td><pre>USE_VTX_VRS_RATE</pre></td>
<td>Use the VRS rates output from the Vertex Shader stage (in the z-channel of VS_OUT_MISC_VEC).</td>
</tr>
<tr>
<td><pre>PA_CL_VRS_CNTL</pre></td>
<td>
<pre>VERTEX_RATE_COMBINER_MODE
PRIMITIVE_RATE_COMBINER_MODE
HTILE_RATE_COMBINER_MODE
SAMPLE_ITER_COMBINER_MODE
EXPOSE_VRS_PIXELS_MASK
CMASK_RATE_HINT_FORCE_ZERO
</pre>
</td>
<td>
Vertex Rate Combiner Mode: Controls how the vertex VRS rate will be calculated from the state-based VRS rate and the exported vertex rate.<br/><br/>
Primitive Rate Combiner Mode: Controls how the primitive VRS rate will be calculated from the exported primitive VRS rate and the vertex rate.<br/><br/>
HTile Rate Combiner Mode: Controls how each tile's VRS rate will be calculated from the primitive's VRS rate and the VRS rate encoded in the HTile.<br/><br/>
Sampler Iter Combiner Mode: Controls how the tile's VRS rate will be combined with the value provided in the PS_ITER_SAMPLES state to form the rate used for rendering.<br/><br/>
Expose VRS Pixels Mask: Controls how the shader input mask of a coarse pixel is generated.<br/><br/>
CMask Rate Hint Force Zero: Zero out the VRS rate for tiles rendered to CMask.
</td>
</tr>
<tr>
<td><pre>GL2C_CM_CTRL2</pre></td>
<td><pre>VRS_DISABLE</pre></td>
<td>When set to one, disable VRS features in DCC.</td>
</tr>
</table>

## VRS resources
To view a per-vertex VRS rate, select **VS Output** in the resource list as shown in the following figure.
The shading rate image is viewable in the OM stage when used.

![PIX resource list for VS Output](pix-vrs-resources.png)

## See also  

 [Analyzing GPU performance](../features\graphics\overviews\presentations\xdd2024/gpu-performance-tips-and-tricks.md)

 [PIX](./pix-gpu-resources.md)


