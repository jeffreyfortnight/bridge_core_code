---
author: sdgmiller
title: "Why Variable Rate Shading?"
description: "Describes why the Variable Rate Shading feature is useful."
kindex:
- VRS, Why Variable Rate Shading?
- Why Variable Rate Shading?
ms.author: jianyelu
ms.topic: article
edited: 03/03/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Why Variable Rate Shading?

Because of performance constraints, graphics renderers can't always afford to deliver the same quality level on every part of their output image. Variable Rate Shading (VRS), or *coarse pixel shading*, is a mechanism to enable allocation of rendering performance/power at varying rates across the rendered image.

Visually, there are cases where shading rate can be reduced with little or no reduction in perceptible output quality, leading to "free" performance.

## Today's model: multisample antialiasing (MSAA) and supersampling
Without VRS, the only means of controlling shading rate is MSAA with sample-based execution, or *supersampling*. 

MSAA is a mechanism to reduce geometric aliasing and improve the rendering quality of an image as compared to non-MSAA. The MSAA sample count, which can be 1x, 2x, 4x, 8x, or 16x, governs the number of samples allocated per render target pixel. The MSAA sample count must be known up front when the target is allocated, and can't be changed thereafter.

Supersampling causes the pixel shader to be invoked once per sample at a higher quality, but also at a higher performance cost as compared to per-pixel execution.

Applications can control the shading rate by choosing between per-pixel-based execution or MSAA-with-supersampling. These two choices don't provide very fine control. In cases such as objects behind heads up display (HUD) elements, transparencies, blurs (such as depth-of-field and motion), and optical distortions due to VR optics, a lower shading rate might be preferred as compared to the rest of the image, but it's not possible because the shading quality and costs are fixed over the entire image. 

## New model: VRS
The new VRS model extends MSAA with supersampling into the opposite, "coarse pixel" direction, by adding a new concept of *coarse shading*. This is where shading can be performed at a frequency coarser than a pixel. In other words, a group of pixels can be shaded as a single unit. The result is then broadcast to all the samples in the group.

A coarse shading API allows apps to specify the number of pixels that belong to a shaded group. The coarse pixel size can be varied after the render target is allocated. As a result, different portions of the screen or different draw passes can have different subsampling rates.

The following table describes which MSAA level is supported with which coarse pixel size. Some aren't supported on any platform, while others are conditionally enabled based on a cap (AdditionalShadingRatesSupported). Note that the AdditionalShadingRatesSupported cap is false on Xbox Series X&#124;S hardware.

![coarsePixelSizeSupport](CoarsePixelSizeSupport.PNG)

There exists a 2 &#215; 4 cap and not 4 &#215; 2 for 2x MSAA due to currently known hardware plans across some platforms.

For what is exposed by Tiers 1 and 2, and in the current plan for this feature, there's no coarse-pixel-size-and-sample-count combination where hardware must track more than 16 samples per pixel shader invocation. For illustration purposes, they're halftone-shaded in the previous table.

## See also

[Variable Rate Shading overview](vrs-overview.md)  

[Variable Rate Shading feature design](./vrs-feature.md)  

[Variable Rate Shading Direct3D 12 API](./vrs-api.md)  

