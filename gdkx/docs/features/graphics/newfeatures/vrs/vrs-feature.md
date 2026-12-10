---
author: sdgmiller
title: "Variable Rate Shading feature design"
description: "Describes the feature design of Variable Rate Shading."
kindex:
- VRS, Feature Design
- Variable Rate Shading Feature Design
ms.author: jianyelu
ms.topic: article
edited: 03/05/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Variable Rate Shading (VRS) feature design

This topic was created from the [Variable Rate Shading spec](https://github.com/microsoft/DirectX-Specs/blob/main/d3d/VariableRateShading.md) and updated for Xbox Series X&#124;S hardware (clearly marked with keyword "Xbox Series X&#124;S"). This topic will be further updated in a subsequent Microsoft Game Development Kit (GDK) release.

## Feature tiering

A multiple-tier implementation is proposed with two user-queryable caps. Features for each tier are described in greater detail following this table.


<table> 
    <tr>
        <td><b>Feature</b></td>
        <td><b>Tier 1 (PC)</b></td>
        <td><b>Tier 2 (PC)</b></td>
        <td><b>Tier 2.x (Xbox Series X&#124;S)</b></td>
    </tr>
    <tr>
        <td>Per draw rate selection</td>
        <td>Yes</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Supports request for 1x1, 1x2, 2x1, and 2x2 coarse pixel size</td>
        <td>Yes</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Shading rate 1x2 is guaranteed available if requested</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Coarse shading is guaranteed available when programmable sample positions are used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Coarse shading is guaranteed available when conservative rasterization is used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Additional coarse pixel sizes (see previous information)</td>
        <td>CAP (<i>AdditionalShadingRatesSupported</i>)</td>
        <td>CAP (<i>AdditionalShadingRatesSupported</i>)</td>
        <td>No</td>
    </tr>
    <tr>
        <td>Per provoking vertex rate selection when one viewport is used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Per provoking vertex rate selection when multiple viewports are used</td>
        <td>No</td>
        <td>CAP (<i>SupportsPerVertexShadingRateWithMultipleViewports</i>)</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Screen-space image&ndash;based rate selection</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr> 
    <tr>
        <td>SV_ShadingRate PS input</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Subpixel rasterization offset</td>
        <td>No</td>
        <td>No</td>
        <td>Yes (coming post-November 2019 Microsoft Game Development Kit (GDK))</td>
    </tr>
    <tr>
        <td>Feedback surface</td>
        <td>No</td>
        <td>No</td>
        <td>Yes (coming post-November 2019 Microsoft Game Development Kit (GDK))</td>
    </tr>
    <tr>
        <td>Hybrid multisample antialiasing (MSAA) (continuum of shading rates between coarse and per-sample execution with MSAA)</td>
        <td>No</td>
        <td>No</td>
        <td>Yes (coming post-November 2019 Microsoft Game Development Kit (GDK))</td>
    </tr>
    <tr>
        <td>Shader can get or set SV_Coverage when coarse pixel shading is used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>SampleMask may be something other than full mask when coarse pixel shading is used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Pull model can be used when coarse pixel shading is used</td>
        <td>No</td>
        <td>Yes</td>
        <td>Yes</td>
    </tr>
    <tr>
        <td>Target OS release</td>
        <td>Windows 10 May&nbsp;2019 Update (also known as 19H1)</td>
        <td>Windows 10 May&nbsp;2019 Update (also known as 19H1)</td>
        <td>November 2019 Microsoft Game Development Kit (GDK) for Xbox Series X&#124;S</td>
    </tr>
</table>


### Tier 1 (PC)

* Shading rate can only be specified on a per-draw basis, nothing more granular than that.
* Shading rate applies uniformly to what is drawn independently of where it lies within the rendertarget.
* Use of 1x2, programmable sample positions, or conservative rasterization might cause fall-back into fine shading.

### Tier 2 (PC)

* Shading rate can be specified on a per-draw-basis, as in Tier 1. It can also be specified by a combination of per-draw-basis, and both of the following:
  * Semantic from the per-provoking-vertex.
  * A screen-space image.
* Shading rates from the three sources are combined using a set of combiners.
* Screen-space image tile size is 16x16 or smaller.
* Shading rate requested by the app is guaranteed to be delivered exactly (for precision of temporal and other reconstruction filters). 
* SV_ShadingRate PS input is supported.
* The per-provoking vertex rate, also referred to here as a *per-primitive rate*, is valid when one viewport is used and SV_ViewportIndex isn't written to.
* The per-provoking vertex rate, also referred to as a per-primitive rate, can be used with more than one viewport if the SupportsPerVertexShadingRateWithMultipleViewports cap is marked *true*. Additionally, in that case, it can be used when SV_ViewportIndex is written to.

### Tier 2.x (Xbox Series X&#124;S)

Xbox Series X&#124;S hardware supports VRS Tier 2, with the following extensions.

* Tile size on Xbox Series X&#124;S hardware is always 8x8.
* The cap of AdditionalShadingRatesSupported always returns _FALSE_, and SupportsPerVertexShadingRateWithMultipleViewports always returns _TRUE_ (see the following details).
* The following extra features are planned for subsequent Microsoft Game Development Kit (GDK) releases.
  * Subpixel rasterization offset
  * Hybrid MSAA
  * Feedback surface

### List of caps

* AdditionalShadingRatesSupported:
  * Boolean type.
  * Indicates whether 2x4, 4x2, and 4x4 coarse pixel sizes are supported for single sampled rendering, and whether coarse pixel size 2x4 is supported for 2xMSAA.
  * This cap always returns FALSE on Xbox Series X&#124;S hardware.
* SupportsPerVertexShadingRateWithMultipleViewports:
  * Boolean type.
  * Indicates whether more than one viewport can be used with the per-vertex (also referred to as per-primitive) shading rate.
  * This cap always returns TRUE on Xbox Series X&#124;S hardware.

## Specifying shading rate

For flexibility in applications, there are a variety of mechanisms provided to control the shading rate. Different mechanisms are available, depending on the hardware feature tier.

### Pipeline state

This is the simplest mechanism for setting the shading rate, available on Tier 1 and above.

The app can specify a subsampling level in the command buffer. This API takes a single enum argument. The API provides an overall control of the level of quality for rendering&mdash;an ability to set the shading rate on a per-draw basis. 

Values for this state are expressed through the enumeration D3D12_SHADING_RATE.

#### Coarse pixel size support

The shading rates 1x1, 1x2, 2x2 and 2x2 can be requested on all tiers.

There's a cap, AdditionalShadingRatesSupported, to indicate whether 2x4, 4x2, and 4x4 are available on the device.

### Screen-space image (image-based)

On Tier 2 and higher, pixel shading rate can be specified by a screen-space image.

The screen-space image allows the app to create a "level of detail (LOD) mask" image, indicating regions of varying quality, such as areas that will be covered by motion blur, depth-of-field blur, transparent objects, or heads up display (HUD) UI elements. The resolution of the image is in macroblocks, not the resolution of the render target. In other words, the subsampling data is specified at a granularity of 8x8 or 16x16 pixel tiles as indicated by the VRS tile size.

#### Tile size

The app can query an API to know the supported VRS tile size for its device. 

Tiles are square, and the size refers to the tile's width or height in texels.

If the hardware doesn't support Tier 2 VRS, the capability query for the tile size will yield 0.

If the hardware does support Tier 2 VRS, the tile size is one of the following:

* 8
* 16
* 32

> [!NOTE]
> The tile size on Xbox Series X&#124;S is always 8x8.

#### Screen-space image size

For a render target of size {rtWidth, rtHeight}, by using a specified tile size called VRSTileSize, the screen-space image that will cover it is of the following dimensions.

```
 {ceil((float)rtWidth / VRSTileSize), ceil((float)rtHeight / VRSTileSize)}.
```

The screen-space image's top left (0, 0) is locked to the render-target's top left (0, 0).

To look up the (x,y) coordinate of a tile that corresponds to a particular location in the render target, divide the window-space coordinates of (x, y) by the tile size, ignoring fractional bits.

If the screen-space image is larger than it needs to be for a specified render target, the extra portions at the right and/or bottom aren't used.

If the screen-space image is too small for a specified render target, any attempted read from the image beyond its actual extents yields a default shading rate of 1x1. Because the screen-space image's top left (0, 0) is locked to the render-target's top left (0, 0), and "reading beyond the render-target extents" means reading too-great of values for x and y.

#### Format, layout, resource properties

The format of this surface is a single-channel 8-bit surface (DXGI_FORMAT_R8_UINT).

The resource is dimension TEXTURE2D.

It can't be arrayed or mipped. It must explicitly have one mip level.

It has sample count 1 and sample quality 0.

It has texture layout UNKNOWN. It implicitly can't be row-major layout because cross-adapter isn't allowed.

The expected way in which the screen-space image data is populated is to either:

1. Write the data by using a compute shader. The screen-space image is bound as an unordered view access (UAV).
2. Copy the data to the screen-space image.

When creating the screen-space image, the following flags are permitted.

* NONE
* ALLOW_UNORDERED_ACCESS
* DENY_SHADER_RESOURCE

The following flags aren't permitted.

* ALLOW_RENDER_TARGET
* ALLOW_DEPTH_STENCIL
* ALLOW_CROSS_ADAPTER
* ALLOW_SIMULTANEOUS_ACCESS
* VIDEO_DECODE_REFERENCE_ONLY

The resource's heap type can't be UPLOAD or READBACK.

The resource can't be SIMULTANEOUS_ACCESS. The resource isn't allowed to be cross-adapter.

#### Data

Each byte of the screen-space image corresponds to a value of the D3D12_SHADING_RATE enum.

#### Resource state

A resource needs to be transitioned into a read-only state when used as a screen-space image. A read-only state, D3D12_RESOURCE_STATE_SHADING_RATE_SOURCE, is defined for this purpose. 

The image resource is transitioned out of that state to become writable again.

> [!IMPORTANT]
> On Xbox Series X&#124;S, the transition to read-only state must happen before (on the GPU timeline) setting the shading rate image. This is a notable difference from PC, where it is possible to set the shading rate image before transitioning it into readable state.

#### Setting the image

The screen-space image for specifying shader rate is set on the command list.

A resource that has been set as a shading rate source can't be read or written from any shader stage.

A *null* screen-space image can be set for specifying shader rate. This has the effect of 1x1 being consistently used as contribution from the screen-space image. The screen-space image can initially be considered set to *null*.

#### Promotion and decay

A screen-space image resource doesn't have any special implications with respect to promotion or decay.

### Per-primitive attribute

A *per-primitive attribute* adds the ability to specify a shading rate term as an attribute from a provoking vertex. This attribute is flat-shaded (that is, propagated to all pixels in the current triangle or line primitive). Use of a per-primitive attribute can enable finer-grained control of image quality compared to the other shading rate specifiers.

The per-primitive attribute is a settable semantic called SV_ShadingRate. It exists as part of shader model 6_4.

If a VS or GS sets SV_ShadingRate but VRS isn't enabled, the semantic-setting has no effect.
If no value for SV_ShadingRate is specified per-primitive, a shading rate value of 1x1 is assumed as the per-primitive contribution.

Setting SV_ShadingRate is permitted from VS or GS stages. It isn't permitted from other stages (for example, DS).

#### Interaction with view instancing

Applications can output SV_ShadingRate in a view-dependent manner. In other words, if an application outputs different SV_ShadingRates for different values of SV_ViewID, the resulting view instances have different per-primitive shading rates.

### Combining shading rate factors

The various sources of shading rate are applied in sequence by using the following diagram.

![Diagram showing how the sequence of combiners, starting with provoking vertex shading rate from a VS or a primitive from a GS into a combiner, and then combinging the image based shading rate to come up with the final rate](Combiners.PNG)

Each pair of A and B is combined by using a combiner.

When specifying a shader rate by vertex attribute:

* If a geometry shader is used, the shading rate can be specified through that shader. 
* If a geometry shader isn't used, the shading rate is specified by the provoking vertex.

#### List of combiners

The following combiners are supported. Using a Combiner (C) and two inputs (A and B):

* Passthrough. C.xy = A.xy
* Override. C.xy = B.xy
* Higher quality. C.xy = min(A.xy, B.xy)
* Lower quality. C.xy = max(A.xy, B.xy)
* Apply cost B relative to A. C.xy = min(maxRate, A.xy + B.xy)

This is where *maxRate* is the largest permitted dimension of coarse pixel on the device. This would be:

* D3D12_AXIS_SHADING_RATE_2X (that is, a value of 1), if AdditionalShadingRatesSupported is false
* D3D12_AXIS_SHADING_RATE_4X (that is, a value of 2), if AdditionalShadingRatesSupported is true

The choice of combiner for VRS is set on the command list through RSSetShadingRate.

If no combiners are ever set, they stay at the default, which is passthrough.

If the source to a combiner is a D3D12_AXIS_SHADING_RATE, which isn't allowed in the support table, the input is sanitized to a shading rate that's supported.

If the output of a combiner doesn't correspond to a shading rate that's supported on the platform, the result is sanitized to a shading rate that's supported.

### Default state and state clearing

All shading rate sources, the following, have a default of D3D12_SHADING_RATE_1X1.

* The pipeline state&ndash;specified rate
* The screen-space image&ndash;specified rate
* The per-primitive attribute

The default combiners are {PASSTHROUGH, PASSTHROUGH}.

If no screen-space image is specified, a shading rate of 1X1 is inferred from that source.

If no per-primitive attribute is specified, a shading rate of 1X1 is inferred from that source.

ID3D12CommandList::ClearState resets the pipeline-state-specified rate to default, and the selection of the screen-space image to the default of "no screen-space image."

## Querying shading rate: SV_ShadingRate

It's useful to know what shading rate was selected by the hardware at any particular pixel shader invocation. This could enable a variety of optimizations in the PS code. A PS-only system variable, SV_ShadingRate, provides information about the shading rate.

### Type

The type of this semantic is uint.

### Data interpretation

The data is interpreted as D3D12_SHADING_RATE enum.

### If VRS isn't being used

If coarse-pixel shading isn't being used, SV_ShadingRate is read back as a value of 1x1, indicating fine pixels.

### Behavior under sample-based execution

A pixel shader fails compilation if it inputs SV_ShadingRate and also uses sample-based execution&mdash;for example, by inputting SV_SampleIndex or using the sample interpolation keyword. 

### Remarks on deferred shading

Deferred shading applications' lighting passes might need to know which shading rate was used for which area of the screen. This is so their lighting pass dispatches can launch at a coarser rate. The SV_ShadingRate variable can be used to accomplish this if it's written out to the gbuffer.

### Remarks on Tier 1 devices

Tier 1 devices don't support SV_ShadingRate. However, if an application needs to query the shading rate on Tier 1 hardware, it could work around this limitation by taking X and Y screen-position gradients to ascertain coarse pixel width and height, respectively.

## Depth and stencil

When coarse-pixel shading is used, depth and stencil and coverage are always computed and emitted at the full sample resolution.

### Import and export of depth and stencil

If a pixel shader imports or exports depth or stencil (for example, by SV_Depth, SV_StencilRef, or SV_Position.z), shading occurs at a fine rate. In other words, coarse shading is disabled.

### Remarks for workaround for reading depth and stencil

To work around coarse-shading&ndash;disablement when reading depth or stencil, applications may choose to read them instead by passing them in as an interpolated value to the pixel shader.

## Using the shading rate requested

For all tiers, it's expected that if a shading rate is requested, and it's supported on the device-and-MSAA-level&ndash;combination together with the relevant rendering feature areas, that's the shading rate delivered by the hardware.

A requested shading rate means a shading rate computed as an output of the combiners (see the "Combining shading rate factors" section earlier in this topic).

A supported shading rate is 1x1, 1x2, 2x1, or 2x2 in a rendering operation where the sample count is less than or equal to four. If the *AdditionalShadingRatesSupported* cap is true, 2x4, 4x2, and 4x4 are also supported shading rates for some sample counts (for more information, see the table in the "New model" section of the [Why Variable Rate Shading?](./why-vrs.md) topic). On some VRS Tier 1 platforms, coarse shading isn't guaranteed in certain situations (see the "Feature tiering" section earlier in this topic).

## Screen-space derivatives

Calculations of pixel-to-adjacent-pixel gradients are affected by coarse pixel shading. For example, when 2x2 coarse pixels are used, a gradient will be twice the size as compared to when coarse pixels aren't used. Apps may want to adjust shaders to compensate for this&mdash;or not, depending on the desired functionality.

Because mips are chosen based on a screen-space derivative, the usage of coarse pixel shading affects mip selection. Usage of coarse pixel shading will cause lesser-detailed mips to be selected as compared to when coarse pixels aren't used.

## Attribute interpolation

Inputs to a pixel shader are interpolated based on their source vertices. Because VRS affects the areas of the target written by each invocation of the pixel shader, it interacts with attribute interpolation. The three types of interpolation are center, centroid, and sample.

### Center

The center interpolation location for a coarse pixel is the geometric center of the full coarse pixel area. 
SV_Position is always interpolated at the center of the coarse pixel region.

### Centroid

When coarse pixel shading is used with MSAA, for each fine pixel, there will still be writes to the full number of samples allocated for the target's MSAA level. The centroid interpolation location will consider all samples for fine pixels within coarse pixels. That being said, the centroid interpolation location is defined as the first covered sample, in increasing order of sample index. The sample's effective coverage is and-ed with the corresponding bit of the rasterizer state SampleMask. 

> [!NOTE]
> When coarse pixel shading is used on Tier 1, SampleMask is always a full mask. If SampleMask is configured to not be a full mask, coarse pixel shading is disabled on Tier 1.
>
>Also note that centroid on Xbox Series X&#124;S hardware isn't compliant to previous specifications.

### Sample-based execution

Sample-based execution, or *supersampling*&mdash;which is caused by use of the sample interpolation feature&mdash;can be used with coarse pixel shading, and causes the pixel shader to be invoked per sample. For targets of sample count *n*, the pixel shader is invoked *n* times per fine pixel.

### EvaluateAttributeSnapped

Pull-model intrinsics aren't compatible with coarse pixel shading on Tier 1. If there's an attempt to use pull-model intrinsics with coarse pixel shading on Tier 1, coarse pixel shading is automatically disabled.

The intrinsic EvaluateAttributeSnapped is allowed to be used with coarse pixel shading on Tier 2. Its syntax is the same as it has always been.

```
numeric EvaluateAttributeSnapped(
    in attrib numeric value, 
    in int2 offset);
```

For context, EvaluateAttributeSnapped has an offset parameter with two fields. When used without coarse pixel shading, just the lower-order four bits out of the full 32 are used. These four bits represent the range [-8, 7]. This range spans a 16x16 grid within a pixel. The range is such that the top and left edges of the pixel are included, and the bottom and right edges aren't. Offset (-8, -8) is at the top-left corner, and offset (7, 7) is by the bottom-right corner. Offset (0, 0) is the center of the pixel.

When used with coarse pixel shading, EvaluateAttributeSnapped's offset parameter is capable of specifying a wider range of locations. The offset parameter selects a 16x16 grid for each fine pixel, and there are multiple fine pixels. The expressible range and consequent number of bits used depends on the coarse pixel size. The top and left edges of the coarse pixel are included, and the bottom and right edges aren't.

The following table describes the interpretation of EvaluateAttributeSnapped's offset parameter for each coarse pixel size.

#### EvaluateAttributeSnapped's offset range

|Coarse pixel size  |Indexable range             |Representable range size  |Number of bits needed {x, y}  |Binary mask of usable bits          |
|------------------:|---------------------------:|-------------------------:|-----------------------------:|-----------------------------------:|
|1x1 (fine)         |{\[-8, 7\], \[-8, 7\]}      |{16, 16}                  |{4, 4}                        |{000000000000xxxx, 000000000000xxxx}|
|1x2                |{\[-8, 7\], \[-16, 15\]}    |{16, 32}                  |{4, 5}                        |{000000000000xxxx, 00000000000xxxxx}|
|2x1                |{\[-16, 15\], \[-8, 7\]}    |{32, 16}                  |{5, 4}                        |{00000000000xxxxx, 000000000000xxxx}|
|2x2                |{\[-16, 15\], \[-16, 15\]}  |{32, 32}                  |{5, 5}                        |{00000000000xxxxx, 00000000000xxxxx}|
|2x4                |{\[-16, 15\], \[-32, 31\]}  |{32, 64}                  |{5, 6}                        |{00000000000xxxxx, 0000000000xxxxxx}|
|4x2                |{\[-32, 31\], \[-16, 15\]}  |{64, 32}                  |{6, 5}                        |{0000000000xxxxxx, 00000000000xxxxx}|
|4x4                |{\[-32, 31\], \[-32, 31\]}  |{64, 64}                  |{6, 6}                        |{0000000000xxxxxx, 0000000000xxxxxx}|

The following tables are a guide for conversion to from the fixed-point to decimal and fractional representation. The first usable bit in the binary mask is the sign bit, and the rest of the binary mask contains the numerical portion.

The number scheme for four-bit values passed into EvaluateAttributeSnapped isn't anything new brought about by VRS. It's reiterated here for completeness.  

#### For four-bit values

| Binary value | Decimal  | Fractional |
|-------------:|---------:|-----------:|
|         1000 |-0.5f     |-8 / 16     |
|         1001 |-0.4375f  |-7 / 16     |
|         1010 |-0.375f   |-6 / 16     |
|         1011 |-0.3125f  |-5 / 16     |
|         1100 |-0.25f    |-4 / 16     |
|         1101 |-0.1875f  |-3 / 16     |
|         1110 |-0.125f   |-2 / 16     |
|         1111 |-0.0625f  |-1 /16      |
|         0000 |0.0f      |0 / 16      |
|         0001 |-0.0625f  |1 / 16      |
|         0010 |-0.125f   |2 / 16      |
|         0011 |-0.1875f  |3 / 16      |
|         0100 |-0.25f    |4 / 16      |
|         0101 |-0.3125f  |5 / 16      |
|         0110 |-0.375f   |6 / 16      |
|         0111 |-0.4375f  |7 / 16      |

#### For five-bit values

| Binary value | Decimal  | Fractional |
|-------------:|---------:|-----------:|
|        10000 |-1        |-16 / 16    |
|        10001 |-0.9375   |-15 / 16    |
|        10010 |-0.875    |-14 / 16    |
|        10011 |-0.8125   |-13 / 16    |
|        10100 |-0.75     |-12 / 16    |
|        10101 |-0.6875   |-11 / 16    |
|        10110 |-0.625    |-10 / 16    |
|        10111 |-0.5625   |-9 / 16     |
|        11000 |-0.5      |-8 / 16     |
|        11001 |-0.4375   |-7 / 16     |
|        11010 |-0.375    |-6 / 16     |
|        11011 |-0.3125   |-5 / 16     |
|        11100 |-0.25     |-4 / 16     |
|        11101 |-0.1875   |-3 / 16     |
|        11110 |-0.125    |-2 / 16     |
|        11111 |-0.0625   |-1 / 16     |
|        00000 |0         |0 / 16      |
|        00001 |0.0625    |1 / 16      |
|        00010 |0.125     |2 / 16      |
|        00011 |0.1875    |3 / 16      |
|        00100 |0.25      |4 / 16      |
|        00101 |0.3125    |5 / 16      |
|        00110 |0.375     |6 / 16      |
|        00111 |0.4375    |7 / 16      |
|        01000 |0.5       |8 / 16      |
|        01001 |0.5625    |9 / 16      |
|        01010 |0.625     |10 / 16     |
|        01011 |0.6875    |11 / 16     |
|        01100 |0.75      |12 / 16     |
|        01101 |0.8125    |13 / 16     |
|        01110 |0.875     |14 / 16     |
|        01111 |0.9375    |15 / 16     |

#### For six-bit values

| Binary value | Decimal  | Fractional |
|-------------:|---------:|-----------:|
|       100000 |-2        |-32 / 16    |
|       100001 |-1.9375   |-31 / 16    |
|       100010 |-1.875    |-30 / 16    |
|       100011 |-1.8125   |-29 / 16    |
|       100100 |-1.75     |-28 / 16    |
|       100101 |-1.6875   |-27 / 16    |
|       100110 |-1.625    |-26 / 16    |
|       100111 |-1.5625   |-25 / 16    |
|       101000 |-1.5      |-24 / 16    |
|       101001 |-1.4375   |-23 / 16    |
|       101010 |-1.375    |-22 / 16    |
|       101011 |-1.3125   |-21 / 16    |
|       101100 |-1.25     |-20 / 16    |
|       101101 |-1.1875   |-19 / 16    |
|       101110 |-1.125    |-18 / 16    |
|       101111 |-1.0625   |-17 / 16    |
|       110000 |-1        |-16 / 16    |
|       110001 |-0.9375   |-15 / 16    |
|       110010 |-0.875    |-14 / 16    |
|       110011 |-0.8125   |-13 / 16    |
|       110100 |-0.75     |-12 / 16    |
|       110101 |-0.6875   |-11 / 16    |
|       110110 |-0.625    |-10 / 16    |
|       110111 |-0.5625   |-9 / 16     |
|       111000 |-0.5      |-8 / 16     |
|       111001 |-0.4375   |-7 / 16     |
|       111010 |-0.375    |-6 / 16     |
|       111011 |-0.3125   |-5 / 16     |
|       111100 |-0.25     |-4 / 16     |
|       111101 |-0.1875   |-3 / 16     |
|       111110 |-0.125    |-2 / 16     |
|       111111 |-0.0625   |-1 / 16     |
|       000000 |0         |0 / 16      |
|       000001 |0.0625    |1 / 16      |
|       000010 |0.125     |2 / 16      |
|       000011 |0.1875    |3 / 16      |
|       000100 |0.25      |4 / 16      |
|       000101 |0.3125    |5 / 16      |
|       000110 |0.375     |6 / 16      |
|       000111 |0.4375    |7 / 16      |
|       001000 |0.5       |8 / 16      |
|       001001 |0.5625    |9 / 16      |
|       001010 |0.625     |10 / 16     |
|       001011 |0.6875    |11 / 16     |
|       001100 |0.75      |12 / 16     |
|       001101 |0.8125    |13 / 16     |
|       001110 |0.875     |14 / 16     |
|       001111 |0.9375    |15 / 16     |
|       010000 |1         |16 / 16     |
|       010001 |1.0625    |17 / 16     |
|       010010 |1.125     |18 / 16     |
|       010011 |1.1875    |19 / 16     |
|       010100 |1.25      |20 / 16     |
|       010101 |1.3125    |21 / 16     |
|       010110 |1.375     |22 / 16     |
|       010111 |1.4375    |23 / 16     |
|       011000 |1.5       |24 / 16     |
|       011001 |1.5625    |25 / 16     |
|       011010 |1.625     |26 / 16     |
|       011011 |1.6875    |27 / 16     |
|       011100 |1.75      |28 / 16     |
|       011101 |1.8125    |29 / 16     |
|       011110 |1.875     |30 / 16     |
|       011111 |1.9375    |31 / 16     |

In the same manner as with fine pixels, EvaluateAttributeSnapped's grid of locations that can be evaluated is centered at the coarse pixel center when using coarse pixel shading.

## SetSamplePositions

When the API SetSamplePositions is used with coarse shading, the API sets the sample positions for fine pixels.

## SV_Coverage

If SV_Coverage is declared as a shader input or output on Tier 1, coarse pixel shading is disabled.

The SV_Coverage semantic is usable with coarse pixel shading on Tier 2 and reflects which samples of an MSAA target are being written.

When coarse pixel shading is used&mdash;allowing multiple source pixels to consist of a tile&mdash;the coverage mask represents all samples that come from that tile.

Because of coarse pixel shading's compatibility with MSAA, the number of coverage bits required to be specified can vary. For example, with a 4x MSAA resource by using D3D12_SHADING_RATE_2x2, each coarse pixel will write to four fine pixels, and each fine pixel has four samples. This means that each coarse pixel will write to a total of 4 &#215; 4 = 16 samples.

The following table indicates how many coverage bits are needed for each combination of coarse pixel size and MSAA level.

### Number of coverage bits needed

![Number of coverage bits](NumberOfCoverageBits.PNG)

As indicated in the previous table, it's not possible to use coarse pixels to write to more than 16 samples at a time by using the VRS feature exposed through Direct3D 12. This restriction is brought about by the Direct3D 12 constraints regarding which MSAA levels are allowed with which coarse pixel size (for more information, see the table in the "New model" section of the [Why Variable Rate Shading?](./why-vrs.md) topic).

### Ordering and format of bits in the coverage mask

Bits of the coverage mask adhere to a well-defined order. The mask consists of the coverages from pixels from left-to-right, then top-to-bottom (column-major) order. Coverage bits are the low-order bits of the coverage semantic and are densely packed together. 

The following table shows the coverage mask format for supported combinations of coarse pixel size and MSAA level.

![Table image showing coarse pixel diagram and coverage bits for coarse pixel size and MSAA level](Coverage1x.PNG)

The following table portrays 2x MSAA pixels, where each pixel has two samples of indices 0 and 1.

The positioning of the labels of samples on the pixels are for illustrative purposes and don't necessarily convey the spatial {X, Y} locations of samples on that pixel, especially because sample positions can be programmatically changed. Samples are referred to by their 0-based index.

![Table image showing coarse pixel diagram and coverage bits for 2x pixel size and MSAA level](Coverage2x.PNG)

The following table shows 4x MSAA pixels, where each pixel has four samples of indices 0, 1, 2, and 3.

![Table image showing coarse pixel diagram and coverage bits for 4x pixel size and MSAA level](Coverage4x.PNG)

## Discard

When the high-level shader language (HLSL) semantic *discard* is used with coarse pixel shading, coarse pixels are discarded.

## Target-independent rasterization (TIR)

TIR isn't supported when subsampling is used.

## Raster order views (ROVs)

ROV interlocks are specified as operating at fine pixel granularity. If shading is performed per sample, interlocks are operating at sample granularity.

## Conservative rasterization

> [!NOTE]
> Conservative rasterization isn't yet supported on Xbox Series X&#124;S hardware. The following description is specifically for PC and included for reference only.

Conservative rasterization is allowed to be used with VRS. It's fully orthogonal with coarse pixel shading for Tier 2 devices and higher. On some Tier 1 devices, it may cause drop-down into fine shading. In any case, when conservative rasterization is used with coarse pixel shading, fine pixels within coarse pixels are conservatively rasterized by being given full coverage.

Because conservative rasterization is applied on a fine-pixel basis, SV_InnerCoverage also operates on a fine-pixel basis when coarse shading is used. 

The mapping of samples that can be covered to bits in SV_InnerCoverage follow the same scheme as SV_Coverage.

For SV_InnerCoverage:

* If a fine pixel has partial coverage, the corresponding bits for that fine pixel are set to 0.
* And if a fine pixel has full coverage, the corresponding bits for that fine pixel are set to 1.

Because conservative rasterization is applied on a fine-pixel basis, SV_InnerCoverage also operates on a fine-pixel basis when coarse shading is used. 

The mapping of samples that can be covered to bits in SV_InnerCoverage follow the same scheme as SV_Coverage.

For SV_InnerCoverage:

* If a fine pixel has partial or no coverage, the corresponding bits for that fine pixel are set to 0.
* And if a fine pixel has full coverage, the corresponding bits for that fine pixel are set to 1.

### Coverage

When conservative rasterization is used, the coverage semantic contains full masks for fine pixels that are covered and 0 for fine pixels that aren't covered.

## Bundles

Variable Rate Shading APIs can be called on bundles.

## Render passes

Variable Rate Shading APIs can be called in render passes.

## See also

[Variable Rate Shading overview](vrs-overview.md)  

[Why Variable Rate Shading?](./why-vrs.md)  

[Variable Rate Shading Direct3D 12 API](./vrs-api.md)  


