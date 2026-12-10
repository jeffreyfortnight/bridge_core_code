---
title: "XF19: Variable-rate shading and sparse lighting"
description: "Describes variable-rate shading and sparse lighting"
kindex:
- Xfest summaries
- Xfest 2019
- Variable-rate shading and sparse lighting
- Xbox Series X|S
- Xbox Series X
- Xbox Series S
- variable-rate shading
- VRS
- sparse lighting
- RSSetShadingRate
- RSSetShadingRateImage
- SV_Depth
- SV_StencilRef
- SV_Coverage
- cmask
- g-buffer
- HTile
- render-target view
- RTV
- Raster Order View
- ROV
- Color block
- Delta Color Compression
- DCC
- screen-space map
- Shading Rate Feedback Surface extension
- pixel shader
- deferred lighting shader
ms.topic: article
permissioned-type: private
ms.date: 02/05/2025
---

#  Variable-rate shading and sparse lighting

This topic describes variable-rate shading (VRS) and sparse lighting. 
VRS is a new Direct3D 12 hardware and software feature for allocating rendering performance/power at varying rates across a rendered image. 
This feature leads to improved performance.
Visually, shading rate reduction has little or no effect on perceptible output quality. 

The November 2019 Microsoft Game Development Kit (GDK) for Xbox Series X&#124;S includes support for VRS Tier 2 on Xbox Series X&#124;S hardware. 

> [!NOTE]
> This information was current as of November 2019. Several features might have changed or been updated since then. 
<!---
## In this topic

* [Introduction: VRS](#introduction)
* [Xbox Series X&#124;S VRS Tier 2.x](#term-anaconda-and-term-lockhart-vrs-tier2x)
* [Xbox Series X&#124;S hardware performance optimizations](#term-scarlett-hardware-performance-optimizations)
* [Sparse lighting](#sparse-lighting-or-sparse-deferred-passes)
* [Integration with other techniques](#integration-with-other-techniques) 
* [Future plans](#future-plans)
* [Next steps](#next-steps)
* [See also](#see-also)
--->
<a id="introduction"></a>

## Introduction: VRS

1080p output and greater resolutions resulted in the development of rendering techniques that reduce pixel shading load.
These techniques include the following:

* Foveated rendering in virtual reality
* Checkerboard rendering
* Temporal upscaling

VRS was the next logical step in this progression.
VRS for PCs shipped in March 2019.
It's currently available on DirectX 12 and Windows 10 by using Intel Ice Lake (Tier 1) and NVIDIA Turing (Tier 2) technologies. 
AMD is producing improved graphics cards for PCs built with the new RDNA2 microarchitecture during the Holiday 2020 time frame.

For more information about VRS, see the following:

**Microsoft Game Dev**

* [Variable Rate Shading Update Xbox Series Consoles](https://www.youtube.com/watch?v=pPyN9r5QNbs) 
* [Tier 2 Variable Rate Shading in Gears](https://www.youtube.com/watch?v=-exWLpgnOJ4)

**Game Developers Conference (GDC) 2019**

* Microsoft: [Boost Rendering Performance with Variable Rate Shading](https://www.youtube.com/watch?v=f-SklVb2MDI)
* Microsoft: [DirectX: Variable Rate Shading, A Deep Dive](https://www.youtube.com/watch?v=2vKnKba0wxk)
* NVIDIA: [Adaptive Shading Overview](https://www.gdcvault.com/browse/gdc-19/play/1026205)

**Siggraph 2019**

* Intel: [Using Variable Rate Shading to improve the user experience](https://www.intel.com/content/www/us/en/developer/videos/use-variable-rate-shading-vrs-to-improve-the-user-experience-in-real-time-game-engines.html)

**Publications**

* [Visually Lossless Content and Motion Adaptive Shading in Games](http://www.leiy.cc/publications/nas/nas-pacmcgit.pdf)

**Samples**

* [PC GitHub: Direct3D 12 variable-rate shading sample](https://github.com/microsoft/DirectX-Graphics-Samples/tree/develop/Samples/Desktop/D3D12VariableRateShading)

### VRS design goals

1. Locally selectable shading rates for fine-tuning the balance between game quality and performance:

   * Full quality where needed.
   * Half-rate, the same rate as checkerboard rendering.
   * Quarter-rate or even less.

2. Depth, stencil, and coverage are always full-rate with perfect edges.
1. VRS is easy to integrate into an existing engine by using the same shaders, with or without VRS turned on.
1. No hole filling, no additional passes or buffers, and no guesswork.
1. Filmic, soft look isn't enforced. Extremely sharp visuals are possible.
1. Compatible with temporal upscaling and multisample antialiasing (MSAA).

### Local scalability

VRS can selectively reduce the shading rate in areas of low-frequency texture detail.
For example:

* Areas with blurs like depth-of-field, motion blur, and bloom
* Low lighting or light saturation situations
* Partial occlusion like transparencies, fog, water, clouds, behind foliage, or heads up display (HUD) elements
* Low-frequency texture detail like particles and half-resolution transparencies

Areas that aren't usually noticed.
For example:

* Screen edges
* Virtual reality eye-tracking safe areas
* Fast-moving objects

**Figure 1. Shading rates control pixel shader (PS) invocations per pixel.**

![Shading rates control pixel shader invocations per pixel](xf19-gr08-s09.png)

Figure 1 shows four VRS shading rates.

* 1 &#215; 1 rate: one PS invocation per pixel. Shade every pixel.
* 2 &#215; 1 rate: one-half PS invocation per pixel. More detail vertically.
* 1 &#215; 2 rate: one-half PS invocation per pixel. More detail horizontally.
* 2 &#215; 2 rate: one-quarter PS invocation per pixel. One-quarter rate. 

Specify the shader rate by using one of the following methods.

### Shading rate sources

There are three ways to specify the shader rate.

* Per-draw call:
  * Tier 1 on Windows PCs.
  * [RSSetShadingRate](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist5/methods/id3d12graphicscommandlist5_rssetshadingrate_public) sets the base shading rate and combiners for VRS.

* Per-provoking vertex or primitive:
  * Tier 2 on Windows PCs and Xbox Series X&#124;S.
  * Export by using [SV_ShadingRate](../../../newfeatures/vrs/vrs-feature.md).

* Screen-space map:

  * Tier 2 on Windows PCs and Xbox Series X&#124;S.
  * [RSSetShadingRateImage](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/interfaces/id3d12graphicscommandlist5/methods/id3d12graphicscommandlist5_rssetshadingrateimage_public) sets the screen-space shading rate image for VRS.
  * `R8_UINT` per tile that contains [D3D12_SHADING_RATE](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/enums/d3d12_shading_rate_public) enumerations.
  * The app queries the tile size, one of 8 &#215; 8, 16 &#215; 16, or 32 &#215; 32.

**Figure 2. Shading rate sources and combiners.**

![Shading rate sources and combiners](xf19-gr08-s11.png)

Figure 2 shows an example of sources and combiners that has three sources and a set of two combiners. 

1. The first combiner takes the draw call shading rates and the export from the per-parameter vertex or per-provoking vertex.
1. The second combiner takes the results from the first combiner and combines them with the screen-space map.
1. The final shading rate goes to the rasterizer.

**Figure 3. Combiner API.**

![Combiner API](xf19-gr08-s12.png)

Figure 3 shows the Combiner API calls in figure 2.
Set the combiners to get the results you want.

**Figure 4. VRS result.**

![VRS Result](xf19-gr08-s13.png)

Figure 4 shows a scene that was rendered with a variable rate at 4K, an 8 &#215; 8 tile size, and without temporal antialiasing (TAA).
This scene was rendered with a lot of shading rate reductions.

**Figure 5. Per-tile shading rate.**

![Per tile shading rate](xf19-gr08-s14.png)

Figure 5 shows the same scene using a Sobel filter and per-tile vote.

The 1 &#215; 1 rate is red.
The 2 &#215; 1 rate is cyan and has more vertical details, showing texture details on the walls on the left and right.
The 1 &#215; 2 rate is yellow and has more horizontal details.
The 2 &#215; 2 rate is black. 

**Figure 6. Magnified area.**

![Magnified area](xf19-gr08-s16.png)

Figure 6 magnifies the stones on the back wall of figure 5 in a 160 &#215; 168 pixel area. 
It's about .3 percent of the original 4K scene. 

* The VRS signal is on the left side of figure 6. 
* The *ground-truth* image, rendered entirely with the 1 &#215; 1 rate, is in the middle of figure 6. 
* The shading rate and absolute error images are on the right side of figure 6.

**Figure 7. Magnified area: 1 &#215; 1 rate.**

![Magnified area: 1 x 1 rate](xf19-gr08-s16a.png)

Figure 7 shows where the shader that was generating the shader rate used the full 1 &#215; 1 rate.
Note that this was done in areas of high contrast.
Also note that the shader picked out the specular reflection on top of the affected stones.

**Figure 8. Magnified area: 2 &#215; 2 rate.**

![Magnified area: 2 x 2 rate](xf19-gr08-s16b.png)

Figure 8 shows where the shader used the  2 &#215; 2 rate on the surface of the stones.
Note the reduction in shading quality for the VRS signal.

**Figure 9. Magnified area: Multiple shading rates.**

![Magnified area: Multiple shading rates](xf19-gr08-s16c.png)

Figure 9 shows areas where multiple shading rates were used on damaged sections of the surface of the stones.

**Figure 10. Magnified area: Half-rates.**

![Magnified area: ](xf19-gr08-s16d.png)

Figure 10 shows areas where half-rate shading was used.
It's useful for preserving details in a particular area.
Without half-rate shading, you must use full-rate shading.

**Figure 11. How much shading did we do?**

![How much shading did we do?](xf19-gr08-s17.png)

Figure 11 shows the amount of shading that was done during screen-rendering. 
The magnified section is 20 &#215; 21 tiles (160 &#215; 168 pixels).

* 94 full-rate tiles (red)
* 143 half-rate tiles (cyan/yellow)
* 183 quarter-rate tiles (black)

PS invocations at 8 &#215; 8 pixels per tile:

* Without VRS = 26,880 PS threads
* With VRS = 13,520 PS threads
* PS invocations divided by the number of pixels = 0.503

### Deriving the screen-space map

We recommend that you use the last frame to predict the current frame. 
For example, the last frame will tell you:

* Where you will do depth-of-field.
* Where motion-blur occurs.
* That there is a low light area or a light saturation area.

A summary of the previous example (figure 4 through figure 11):

* Started with a Sobel filter.
* The results were achieved without using motion reprojection.
* The X and Y convolution kernels were checked against the gradient and luminance, and then compared to a rate.
* Per-tile vote on which shading rate to use.
* If the result of the comparison is non-zero for X or Y, it has a 2 &#215; 1 or 1 &#215; 2 rate.
* We recommend that you use cross-lane intrinsics.

The result is a process with a small API surface, no shader changes, and no MSAA changes. 
A reconstruction pass isn't necessary. 
The VRS surface is complete and ready to render. 

> [!NOTE]
> For an updated filter, see the VRSandSparseLighting sample in the [Microsoft GDK console samples](gdk-samples-list.md#graphics).

**Figure 12. Change in PS invocation location.**

![Change in PS invocation location](xf19-gr08-s19.png)

Figure 12 compares the ground-truth image at the 1 &#215; 1 rate with a VRS signal of the same scene. 

VRS changes the PS invocation location, and this can create problems.
For example:

* VRS can capture details that aren't in the ground-truth image.
* Different shading rates can capture or miss sub-pixel detail.

Sub-pixel detail, or under-sampling, can be a problem. 

* Temporal aliasing when the camera is moving:
  * In this example, we get temporal aliasing issues even without VRS.
* VRS coarse rates might make under-sampling worse.

  * Texture gradients are longer for each coarse axis. 
  * Lower mip selection is automatic and has improved aliasing.
  * Using mesh level of details (LODs) improves performance. 
  * Take care when using shader aliasing.
  * Use TAA to resolve under-sampling rendering issues.

<a id="vrs-on-pc"></a>

### Shading rates

The 1 &#215; 1, 2 &#215; 1, 1 &#215; 2, and 2 &#215; 2 rates are the minimum feature set for VRS.
PCs have an additional capability by using [AdditionalShadingRatesSupported](../../../newfeatures/vrs/vrs-feature.md)  that supports 2 &#215; 4, 4 &#215; 2, or 4 &#215; 4 shading rates. 
The 2x rates seem to be the most effective. 
With 2x rates, it can be difficult to find quality degradation. 
This is especially true with the 2 &#215; 1 and 1 &#215; 2 rates.
4x rates are much easier to see  differences in rendering but are more difficult to use. 
Performance advantages diminish when using 4x rates.

The following are the NVIDIA Tier 2 performance results with the screen-space map.

**Wolfenstein II: The New Colossus**

* Balanced mode has a 6  percent improvement in frames per second (FPS).
* Performance mode has a 9&ndash;10 percent improvement in FPS.
* Source: Digital Foundry

**Civilization VI**

* 8&ndash;17 percent reduction in overall frame time.

> [!NOTE]
> For DOOM Eternal and Gears 5 performance wins and updated information, see the following video: 

[Variable Rate Shading Update Xbox Series Consoles](https://www.youtube.com/watch?v=pPyN9r5QNbs). 

<a id="term-anaconda-and-term-lockhart-vrs-tier2x"></a>

## Xbox Series X&#124;S VRS Tier 2.x

### Xbox Series X&#124;S console support

Xbox Series X&#124;S consoles implemented the PC Tier 2 specification in the November 2019 Microsoft Game Development Kit (GDK) with the following features and exceptions.

Features:

* 1 &#215; 1, 1 &#215; 2, 2 &#215; 1, and 2 &#215; 2 shading rates
* Screen-space map 

Exceptions:

* No 4x mode capability.
* Coverage mask output is currently incorrect if you use MSAA. A fix is planned for this output issue. 
  * [SV_Coverage](../../../newfeatures/vrs/vrs-feature.md) input works correctly.
* Hardware doesn't implement a specification-compliant centroid. 
* [Render target view](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12/structs/d3d12_render_pass_render_target_desc_public) (RTV) is allowed on the shading-rate image map.

### Xbox Series X&#124;S Xbox extensions

Support is planned for:

* Super-sampling with MSAA.
* Sample position offsets.
* Extra combiners.
* Per-primitive shading rate with multiple viewports.
* Shading-rate export from the domain shader.
* Shading-rate feedback surface.

Let us know your feature priorities by using the Microsoft Game Development Kit (GDK) forums.

### Super-sampling with MSAA

Xbox Series X&#124;S supports 2x and 4x super-sampling shading rates.
For example, they're used in 8x MSAA. 
The set of possible PS invocations per pixel is as follows.

* 0.25
* 0.5
* 1
* 2
* 4
* 8

One PS invocation per 2 &#215; 2 rate is the coarsest possible rate.
With 8&#215; MSAA, it's effectively a 1/32 rate or 1 PS invocation broadcast to 4 pixels &#215; 8 samples.

**Figure 13. Full matrix of Xbox Series X&#124;S shading rates.**

![Full matrix of Xbox Series X&#124;S shading rates](xf19-gr08-s28.png)

Figure 13 shows a matrix of Xbox Series X&#124;S shading rates that consider the super-sampling domain.
The matrix shows the number of PS invocations per pixel. 
Note that there are no rectangular modes in the super-sampling domain.

### HTile and the screen-space map

 In Xbox Series X&#124;S, the shading rate is written to a screen-space map, which is then transcoded into [HTile](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/enums/d3d12xbox_shading_rate_settings_htile_mode_type) where the rasterizer reads the shading rate.

* The tile size is always 8 &#215; 8. No query is required. 
* The tile is read during rasterization. No extra bandwidth is required.
* An Xbox extension could perform a depth clear and set the shading-rate map in a single pass. This improves performance.

#### Two new HTile encodings

Two new HTile encodings with Stencil are now available.

* Without support for the super-sampling shading rate:
  * Spare bits 10&ndash;11 in the HTile Stencil are used to store the shading rate. 

* With support for the super-sampling shading rate:
  * Four bits are required for the shading rate. HTile loses its second Hi-Stencil pre-test (bits 6&ndash;7). The first pre-test remains.

In the November 2019 Microsoft Game Development Kit (GDK), all HTiles are the second encoding. 
In the future, expect a "never VRS" resource flag that returns a "no stencil" HTile format for extra precision. 
Support will be added to the Microsoft Game Development Kit (GDK) for the first HTile format. 

### Xbox Series X&#124;S implementation details

When `RSSetShadingRateImage` is called, it transcodes the content into an HTile. 
If there isn't a bound HTile, a temporary HTile is allocated from the command list's command allocator. 
This enables VRS without depth. 
VRS can be used for things like post-processing. 
If the allocation fails because of lack of memory, VRS is turned off.

If you change the depth stencil view (DSV), we recommend that you first call `RSSetShadingRateImage(nullptr)`. 
Otherwise, you might pay the transcode cost again if the DSV has the same dimensions. 

An RTV larger than 4K fails.
A fix for this issue is planned for the April 2020 Microsoft Game Development Kit (GDK). 

### Xbox Series X&#124;S has extra combiners

**Figure 14. Xbox Series X&#124;S has extra combiners.**

![Xbox Series X&#124;S has extra combiners](xf19-gr08-s32.png)

Figure 14 shows the additional combiners in Xbox Series X&#124;S. 
We can expose them if there is demand. 

### PS invocation location

Xbox Series X&#124;S hardware supports center, centroid, and programmable sample offsets that can change the invocation location of the pixel shader. 

* 4-bit offset for each shading rate
* The location at which the PS is invoked can change per frame cycle

### VRS incompatibilities

There are a few things that are incompatible with VRS and turn it off in Xbox Series X&#124;S.
This occurs when the PS location doesn't align with the depth sample or the stencil sample.

* Post-depth coverage mask
* [Raster Order Views](../../../newfeatures/vrs/vrs-feature.md) (ROVs)
* [SV_Depth](../../../newfeatures/vrs/vrs-feature.md) import
  * Pass via interpolator instead. See the `__XBOX_SV_POS_ZW_VIA_ATTRIBUTE` shader compiler define that does this for you.
* Writing `SV_Depth` or [SV_StencilRef](../../../newfeatures/vrs/vrs-feature.md)

### Shading Rate Feedback Surface extension

The Shading Rate Feedback Surface extension does the following:

* Takes 2 bits from [cmask](../features\graphics\overviews/cmask-decoding.md)
* Records if a triangle was rendered at a fine rate or a course rate in each axis
* Removes the fast-clear functionality from `cmask`
* Is incompatible with the `cmask` process for fast compositing

### Platform support roundup

**Figure 15. Platform support.**

![Platform support](xf19-gr08-s36.png)

Figure 15 shows the feature support for each platform. 

> [!NOTE]
> This information was current as of November 2019. Several features might have changed or been updated since then. 

Be aware of the following:

* Xbox Series X&#124;S supports the most feature sets.
* With small features, it's better to use 8 &#215; 8 tiles rather than 16 &#215; 16 tiles because they boost the shading rate for fewer pixels. 

<a id="term-scarlett-hardware-performance-optimizations"></a>

## Xbox Series X&#124;S hardware performance optimizations

Xbox Series X&#124;S performance improvements need to be made along with a reduction in pixel shader loads.

### Color block operations

In the logical graphics pipeline, a color block is one of the last two logical operations before render output.

**Slow paths**

When the RTV is greater than 32 bits per pixel (bpp) or blending is enabled: 

* Without VRS, there are 4 pixels per clock cycle per render backend (RB).
* With VRS, there are 4 pixels per clock cycle per RB. 
However, coarse to fine broadcast takes *n* additional cycles, where *n* equals the number of covered pixels. 

**Fast paths**

When the RTV is less than or equal to 32 bpp and blending isn't enabled:

* Without VRS, you can use the optimized render backend (RB+) with a 2x rate that equals 8 pixels per clock cycle per RB. 
* With VRS, there are 4 pixels per clock cycle per RB for a 1 &#215; 1 rate.
* However, the color block can sideload additional broadcast copies.
  * 4 pixels per clock cycle for a 2 &#215; 1 rate.
  * 8 pixels per clock cycle for a 1 &#215; 2 rate.
  * 8 pixels per clock cycle for a 2 &#215; 2 rate.

There is a cap of 16 pixels per clock cycle per RB. 

Pixel shader work is now improved because the color block can process additional copies. 

### RSSetShadingRate

To use RB+, turn VRS off by calling `RSSetShadingRate(D3D12_SHADING_RATE_1x1, nullptr);`.
Note that `RSSetShadingRate` doesn't roll a context. 

### VRS and delta color compression

Delta color compression (DCC) now has a VRS-aware mode that reduces bandwidth. 

* VRS generates a signal that compresses poorly with regular DCC.
  * Example signal: anchor, delta, zero delta, delta, zero delta. Repeat.
* VRS-aware mode has been added to DCC.
* Optimized for near 4:1 compression on the 2 &#215; 2 rate.
* Significantly improved ratios for 2 &#215; 1 and 1 &#215; 2 rates.

<a id="sparse-lighting-or-sparse-deferred-passes"></a>

## Sparse lighting

VRS writes duplicate g-buffer values and lights them. 
Processing duplicate g-buffer data is wasteful.

### Sparse lighting: Exploiting the VRS signal

To avoid wasting performance, examine the g-buffers for duplicate values, and then identify and light only a subset of pixels.
For example, in a 2 &#215; 2 pixel quad:

* 1 pixel for a 2 &#215; 2 rate
* 2 pixels for a 1 &#215; 2 or a 2 &#215; 1 rate (checkerboard pattern)
* 4 pixels for a 1 &#215; 1 rate 

### Sparse lighting example implementation

An example that uses a 16 &#215; 16 tile size and an 8 &#215; 8 group size is as follows.

1. The compute shader thread compares g-buffer values per 2 &#215; 2 pixels.
1. It then writes out 1&ndash;4 coordinates per thread. Each one has 32 bits per coordinate. 
   * 4 bits for the x-coordinate relative to the tile.
   * 4 bits for the y-coordinate relative to the tile.
   * 3 bits for whether to copy the value in x, y, or on the diagonal (for filling holes).
   * 21 bits are sufficient for a depth value. 
1. One of the outputs is the count of the number of lighting operations needed per screen tile. 

> [!NOTE]
> For updated information, see the following:

[Variable Rate Compute Shaders - Halving Deferred Lighting Time](https://www.youtube.com/watch?v=Sswuj7BFjGo).

[VRSandSparseLighting sample](gdk-samples-list.md#graphics).

### Deferred lighting shader

The deferred lighting shader now dispatches a wave per tile thread instead of a thread per pixel. 

1. The wave loops *n* times through `tileCount`. 
Performance improves when you remove lighting operations that are equal to or greater than one wave's worth of work. 

   When considering Wave32 performance versus Wave64 performance:

   * Wave32 produces a speed-up when there are 224 or less pixels to light.
   * Wave64 produces a speed-up when there are 194 or less pixels to light.

2. The thread reads 32 bits, unpacking coordinate.xy and depth.
3. Do lighting as you usually would.
Light lists are still wave invariant. 
4. Finish with up to three broadcast copies of the lit result.
   * One bit for each horizontal, vertical, and diagonal copy.
   * XOR1 is used to compute destination.xy for each of the three copies.
   * Hole-filling is perfect, pre-computed, and inexpensive.

**Figure 16. Sparse-lit result and count of lighting operations.**

![Sparse lit result and count of lighting operations](xf19-gr08-s47.png)

Figure 16 shows a 4K image of a sparse-lit stone lion's head on the left. 
The count buffer is on the right. 
It shows a significant decrease in lighting operations. 
The stone's g-buffers were tested for exact duplicate values with a small, permitted depth range (LinearZ-permitted delta of 0.001). 

**Figure 17. Lit result, without hole filling.**

![Lit result, with no hole filling](xf19-gr08-s48.png)

Figure 17 shows a magnified image of the lion's eyeball without hole filling. 

* Holes are black pixels.
* 1 &#215; 1 and every sample is lit.
* 2  &#215; 1 and 1 &#215; 2 both look like checkboards.
* 2 &#215; 2 is lighting one sample in four.

Note that the wireframe is visible. 
The problem here is that the shading rate requested isn't necessarily the shading rate that occurs.

For example, consider a 2 &#215; 2 pixel quad shaded at the 2 &#215; 2 rate. 
This can generate one to four PS invocations at zero overdraw.

* One invocation if the pixel quad is covered by a single triangle.
* Four invocations if the quad is covered by four triangles.

Poor mesh LODs have poor VRS results.

**Figure 18. G-buffer comparison with added delta of 0.025.**

![G-buffer comparison with added delta of 0.025](xf19-gr08-s50.png)

Figure 18 shows the result of adding a small, permitted delta in the values during the g-buffer comparison. 
The normal values are on the left. The albedo values are on the right. 
Adding the small delta reduced the number of lighting operations and eliminated the wireframe.
The luma of these images somewhat corresponds to the number of lighting calculations.
This gets close to the optimum set of pixels to light&mdash;1, 2, 3, or 4 per 2 &#215; 2 rate.

**Figure 19. G-buffer exact match.**

![G-buffer exact match](xf19-gr08-s51.png)

Figure 19 shows the lion's head image with the holes filled in.
It's difficult to tell the difference between the two, even when they're magnified.

### G-buffer examination with Xbox Series X&#124;S-specific optimizations

> [!NOTE]
> There is an improved implementation that doesn't involve examining g-buffer content. For more information, see the following video and sample. 

[Variable Rate Compute Shaders - Halving Deferred Lighting Time](https://youtu.be/Sswuj7BFjGo?t=859) 

[VRSandSparseLighting](gdk-samples-list.md#graphics) sample 

G-buffer examination is expensive. 
Xbox Series X&#124;S-specific optimizations include the following:

1. Read the shading-rate map. 
Use the fast path for full rate tiles and process every pixel.
1. Leverage the shading-rate feedback `cmask` surface. 
Use the fast path for reduced rate tiles that are covered by a single triangle.
1. For the remaining tiles:
   1. Read the DCC key, and then exploit the zero deltas.
   1. Do a g-buffer examination.
      * Use the g-buffer hash for optimization. This comes at the cost of storage and bandwidth.
      * Combine the g-buffer reading with passes that are doing something else, like reading depth.

**Figure 20. Sparse-light savings versus regular deferred lighting at 4K.**

![Sparse saving versus regular deferred lighting at 4K](xf19-gr08-s53.png)

Figure 20 shows scene renders that compare sparse-light savings against deferred lighting at 4K. 

* `cmask` and DCC weren't used in these scenes.
* The figure doesn't include savings from VRS or rasterization time.
* The depth discontinuity around pillars causes a large depth partition and a higher light count.
* In the bottom scene, the light count is relatively low.
* The top scene has the highest total elapsed time. 
The bottom scene has the smallest total elapsed time. Improvements scale favorably with scene complexity.

<a id="integration-with-other-techniques"></a>

## Integration with other techniques

### VRS, dynamic resolution scaling, and temporal upscaling

VRS isn't a replacement for dynamic resolution scaling (DRS).

* It's possible to reduce the shading rate when the frame time runs past the target frame time. 
* VRS improvements are unpredictable. They depend on the scene content. Other factors include lighting. 
* DRS has a greater, more predictable effect on frame time.

VRS improvements are a bonus.

* Don't replace DRS. Instead, help DRS achieve higher resolutions.
* Use temporal upscaling to output resolution.

**Figure 21. VRS versus checkerboard rendering on Xbox Series X&#124;S.**

![VRS versus checkerboard rendering on Xbox Series X&#124;S](xf19-gr08-s56.png)

Figure 21 compares VRS and the checkerboard rendering technique on Xbox Series X&#124;S.

### VRS performance factors

VRS performance depends on several factors. 
They include:

* Rasterization efficiency. Parallax, relief, and cone-step mapping are preferred.
* Scene content.
* Overhead of the computing shading rate.
* Cost of the PS and downstream hardware bottlenecks.
* Your personal preferences for performance versus quality.

### Per triangle/per draw call shading rates

Per triangle/per draw call shading rates are a great enhancement to performance.
They lower the GPU cost when compared with the screen-space map.

**Per draw-call:**

* Particles and fast moving objects render to the reflection map.
* Determine if the object is behind a translucency.

**Per triangle:**

* Determine if the triangle is on the opposite side of a water surface relative to the camera. 
* Determine if the triangle is occluded behind foliage or another object. 

<a id="future-plans"></a>

## Future plans

### Xbox only

* Remove the screen-space map. 
  * Write the shading rate directly into HTile. 
  * Perform a depth clear in the same operation. 
* Rotate sample offsets per frame. 
  * This results in a checkerboard-like convergence but provides perfect coverage. 

### PC and Xbox

* Combine shading rate determination with a post-process shader. 
* For rates lower than 1 &#215; 1, but not quite 2 &#215; 2, do the following: 
  * Consider alternating 2 &#215; 1 and 1 &#215; 2 rates per frame, particularly for 60 Hertz titles. 
  * This results in a checkerboard pattern where black squares get 2 &#215; 1 the first frame and 1 &#215; 2 in the next frame. White squares get 1 &#215; 2 the first frame and 2 &#215; 1 in the next frame. 
  * Use coarse TAA jitter instead of sub-pixel TAA jitter. 
  * Add a per-triangle shading rate. 
    * Use the screen-space map unless a coarser rate is specified. This is a great default combiner setting.
* Raytracing.
  * Use the same measure of shading frequency (the map) to control ray count. 
  * Broadcast the ray result to adjacent pixels (sparse raytracing). 

<a id="conclusion"></a>

## Conclusion

VRS is a powerful optimization for PC and Xbox Series X&#124;S devices. 

* VRS offers perfect coverage and local shading rate control. They are big improvements over existing features. 
* It's easy to drop VRS into your engine. VRS integrates well with existing technologies like DRS and temporal upscaling. 
* The largest VRS gains occur when processing traditionally expensive effects, like blurs, shadows, and volumetrics. 
* VRS has very low overhead. 

Exploit the VRS signal by using sparse lighting. 

* Lighting duplicate g-buffer data wastes resources. 
* Other sparse passes are possible. 
* Reuse the count of lighting operations needed per screen tile and their coordinates.

ATG samples provide a stand-alone shader for computing shading rateâ€‹. 
â€‹For more information about VRS, see the VRSandSparseLighting sample in the [Microsoft GDK console samples](gdk-samples-list.md#graphics).

<a id="next-steps"></a>

## Next steps

If you'd like to review information from the presentation materials that are related to this overview, download the following files from [Xbox Developer Download Secure Data Storage (SDS)](https://www.microsoft.com/en-us/software-download/gdk).

* Slide deck: XF2019_Graphics_08_Day2_Variable_Rate_Shading_and_Sparse_Lighting.pptx in Xfest 2019 Graphics Track PowerPoints ([2019.11]-Xfest2019GraphicsTrackPowerPoints.ZIP)
* Video presentation: XF2019_Graphics_08_Day2_Variable_Rate_Shading_and_Sparse_Lighting.mp4 in Xfest 2019 Graphics Track Videos ([2019.11]-Xfest2019GraphicsTrackVideos.ZIP)

<a id="gdk-graphics-presentations"></a>

### Download the Microsoft PowerPoint presentations and videos 

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **Conference Materials**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose one of the following graphics presentations.

   * Xfest 2019 Graphics Track PowerPoints

   * Xfest 2019 Graphics Track Videos

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

<a id="gdk-graphics-samples"></a>

### Download the GDK console samples mentioned in this topic

1. Go to [Game Development Kit (GDK) downloads](https://www.microsoft.com/en-us/software-download/gdk).

1. Under <b>Select file type</b>, select **GDK**, and then select **Confirm**.

1. Under <b>Select build/version number</b>, choose the most recent **Microsoft GDKX (Sample only)** option.

1. Select <b>Download Now</b>, and then wait for the .zip file to finish downloading.

1. Go to your local Downloads folder, and then unzip (extract) the files from the compressed folder.

1. Select **GDKSamples** > **Graphics**. Search for the sample. 

<a id="see-also"></a>

## See also

[DirectX 12 Specs - Variable Rate Shading](https://microsoft.github.io/DirectX-Specs/d3d/VariableRateShading.html)

[Variable Rate Shading](https://github.com/microsoft/DirectX-Specs/blob/main/d3d/VariableRateShading.md)

[Variable Rate Shading overview](../features\graphics\newfeatures\vrs/vrs-overview.md)

[Why Variable Rate Shading?](../../../newfeatures/vrs/why-vrs.md)

[Variable Rate Shading feature design](../../../newfeatures/vrs/vrs-feature.md)

[AMD FidelityFX Variable Shading](https://gpuopen.com/fidelityfx-variable-shading/) 

[Variable Rate Shading Update Xbox Series Consoles](https://www.youtube.com/watch?v=pPyN9r5QNbs)

[Variable Rate Compute Shaders - Halving Deferred Lighting Time](https://www.youtube.com/watch?v=Sswuj7BFjGo)



