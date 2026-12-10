---
author: aablackm
title: "PIX Texture viewer"
description: "Provides details about the PIX Texture viewer."
kindex:
- pixgpu
- gpu, GPU
- GPU Performance
- pipeline
- PIX Texture Viewer
- PIX, texture viewing
- Texture viewing (PIX)
ms.author: danielro
ms.topic: article
edited: 04/30/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# PIX Texture viewer

The PIX Texture viewer is used alongside the Pipeline view to visualize resources as shown in the following screenshot.

![Screenshot of the PIX Texture viewer](PIXTextureViewer2.png)


This topic covers the following:

   *  [Features of the PIX Texture viewer](#ID4EV)
   *  [Tiled resources and Sampler Feedback](#ID4EW)



<a id="ID4EV"></a>


## Features of the PIX Texture viewer

The Texture viewer in PIX displays textures bound as shader resources, render targets, depth stencils, or associated meta-resources: CMask, FMask, HTile, and feedback maps.
The following panels are available to visualize texture and pixel details.

  * **Info:** Texture properties, memory layout, tiling information, object information, and root signature parameters

  * **Visualization:** Multisample visualization for render targets and histogram

  * **Pixel Details:** Pixel coordinates and value, zoomed view, pixel history, and pixel debugger launcher

  * **Console Display:** Controls console display of the resource

  * **UV Atlas**


<a id="ID4EW"></a>

## Tiled resources and Sampler Feedback

Unlike regular textures where an entire mip level either is fully resident or isn't fully resident, a tile resource breaks the slice into small tiles. Residency is controlled at the tile level. This allows the application to make better use of memory, only using higher mip tiles when required.
The Texture viewer displays a checkerboard pattern with tiles floating on top of it for easy visualization of residency.

Sampler Feedback is a new feature in the next-generation consoles that links feedback resources to the main tiled resource. PIX displays these meta-surfaces in the Pipeline view as seen in the following screenshot.

![Screenshot of a tiled resource](PIXTextureViewer-PRT.png)

The Info panel displays the tiling information for the resource: the number of tiles for the entire resource, the shape, width, and height, or each tile and the number of standard mips and packed mips. 

When hovering over the tiles, the tile coordinates are displayed in the status bar. In the previous screenshot, tile 8 (3, 4, 0) is selected. This information is also in the Pixel Details panel.

The residency and feedback maps are small linked resources that specify which mip is resident and which mip is requested by the hardware at the region level (one or more tiles). For more information about these resources, see Sampler Feedback overview in the What's next section. The status bar displays the residency information when hovering over the resource.

## Visualizations

### Diff

The diff visualization features produce a diff image of render targets from two consecutive draws.

There are two diff visualizations available:
* **Diff - Absolute Difference:** Takes the absolute difference of every pixel for two consecutive render targets.
* **Diff - Greatest Channel Delta:** For every pixel, outputs red, green or blue based on the color channel with the greatest absolute difference for every pixel.

Before and after render targets:\
![Screenshot of first draw](before_RT.png) ![Screenshot of next draw](after_RT.png)

#### Diff - Absolute Difference

This diff visualization takes the absolute difference of every pixel and outputs it. Please refer to Pixel Details to view specific channel delta values.

Diff:\
![Screenshot of diff image](absolute_diff.png)

#### Diff - Greatest Channel Delta

This diff visualization takes the absolute difference of every pixel and outputs red green or blue for every pixel depending on the channel that has the greatest delta.

Diff:\
![Screenshot of diff image](greatest_channel_delta_diff.png)

The color of a diff pixel depends on whether the pixel is determined to be a match or not for both render targets.

* **Matched Pixels:** Black.
* **Mismatched Pixels:** Red, green or blue depending on the channel that saw the largest change. If channels have an equal delta, the first channel with the hightest delta will be chosen as the output color.


## What's next

[Sampler Feedback overview](../features\graphics\newfeatures\sfs/sf-overview.md)

## See also

[Analyzing title performance](../tools\tools-console\pix/analyzing-system-performance.md)

[PIX](./pix-gpu-resources.md)

[Xbox console game development (environment and tools)](../_content/TOC.md)


