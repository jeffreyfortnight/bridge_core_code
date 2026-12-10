---
author: sdgmiller
title: "Xbox Series X&#124;S texture layouts"
description: "Describes texture layouts and tiling for Xbox Series X&#124;S."
kindex:
- texture layouts
- texture layouts, overview
ms.author: mattlee
ms.topic: article
edited: 02/11/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Texture layouts and tiling for Xbox Series X&#124;S

## Overview

*Texture tiling*, also known as *texture swizzling*, is the method by which the GPU defines the arrangement of the mipmaps of a texture and how the texels within each mipmap are indexed. This topic describes how the Xbox Series X&#124;S GPU differs from the Xbox One (X) GPUs in both mipmap layout and texel ordering. The Xbox Series X&#124;S GPU has different swizzle patterns than the Xbox One&ndash;generation GPUs. The ordering of texels within a mip level (the *swizzle pattern*) has changed, and the ordering and alignment of mip levels has changed.

As with the Xbox One generation, the XG library is available to compute texture mip layouts and texel swizzling patterns. The Xbox Series X&#124;S version of XG is called XG_XS, and can be used offline as well as at runtime by compiling and linking against xg_xs.h and xg_xs.lib. The API is very similar to the Xbox One XG, with changes made related to swizzle mode (versus tile mode) and some fields changed in output structures to reflect the new attributes of the Xbox Series X&#124;S GPU.

## Mipmap layouts
On the Xbox Series X&#124;S GPU, the mip levels are now in reverse order in memory, with the smallest mip levels (the mip tail) near offset 0 within the texture, followed by increasingly larger mip levels, with the largest mip level (mip 0) at the furthest offset from the texture base address. Array textures are implemented differently, now as an array of mip chains (for example, mips n-0 of slice 0, followed by mips n-0 of slice 1). For the Xbox One&ndash;generation GPUs, an array texture was implemented as a mip chain of arrays (for example, all mip 0 slices, followed by all mip 1 slices).

Offline texture processing code using the XG library will need to adapt to the new Xbox Series X&#124;S layouts, as well as any runtime texture streaming code that made assumptions about mip ordering and alignments.

Mip layouts are based around a texture block size. The choice of swizzle mode (defined as follows) specifies a texture block size. There are five possible block sizes: linear, 256 byte, 4 KB, 64 KB, and variable. Each of the block sizes defines padding dimensions for mip height and width, given the texture dimension (1D, 2D, or 3D) and the element size in bytes. Padding each mip level to block size implies that the mip offsets are aligned to the block size.  

To avoid excessive memory consumption for mipmapped textures using the larger block sizes (4 KB and 64 KB), all mip levels smaller than one block are packed into a one block-sized mip tail that is located at offset 0 in the texture layout. The mip levels in the mip tail are 256-byte aligned.

For the smaller block sizes (linear and 256 byte), mip levels are 256-byte aligned, and differ only in the padding dimensions. 256-byte block mode uses 2D/3D padding dimensions, while the linear block mode always specifies a padding height and depth of 1.

The "variable" block size swizzle modes are supported, but not selected by default by the graphics drivers. The block size for VAR swizzle modes is 512 KB on Anaconda and 128 KB on Lockhart.

The following diagrams show the layouts of a 48 &#215; 24 2D texture with 6 mip levels, using the linear, 256-byte, and 4-KB block modes. The layout for 64 KB is similar to the 4-KB layout, just with a larger block size (and a correspondingly larger mip tail).

![Diagram of a 48 by 24 2D texture with 6 mip levels, using the linear block mode.](miplayout-linear.png)  
The linear layout shows the mip levels ordered from smallest to largest, each level aligned to 256 bytes.

![Diagram of a 48 by 24 2D texture with 6 mip levels, using the 256-byte block mode.](miplayout-256b.png)  
The 256-byte layout shows the mip levels ordered from smallest to largest, each level aligned to a rectangular 256-byte block of texels.

![Diagram of a 48 by 24 2D texture with 6 mip levels, using the 4-KB block mode.](miplayout-4kb.png)  
The 4-KB layout shows the mip levels ordered from smallest to largest, each level aligned to a rectangular 4-KB byte block of texels. The smallest mip levels are packed into a mip tail, and the mip tail fits entirely within one 4-KB block. The 64-KB layout works the same as the 4-KB layout, except with a 64-KB block size.

Array textures are implemented as an array of mip chains. For an array texture of 2 or more slices, imagine 2 or more mip chains placed end to end in memory. The following diagram shows the same 48 &#215; 24 2D texture with 6 mip levels, but this time with 2 array slices.

![Diagram of a 48 by 24 2D texture with 6 mip levels in 4-KB block mode, with 2 array slices.](miplayout-4kb-array.png)

Cube maps and cube map arrays are a special case of array textures where the slice count must be a multiple of 6. For texture addressing purposes, treat cube maps the same way as standard 2D array textures.

3D (volume) textures are implemented like 2D textures, except that each block represents a 3D region of texel elements instead of a 2D rectangle of texel elements. The slices of the volume are implemented like slices of an array texture, except that each slice of the volume has a slice depth larger than 1 due to the block alignment. As a result, individual mip levels of a mipmapped volume texture may be noncontiguous in memory because they are split across multiple slices. Volume textures can't be arrayed.

## XG layout structures

The XGTextureAddressComputer object is the primary interface within XG. It provides layout computation and texel addressing methods. The output layout structure, XG_RESOURCE_LAYOUT, contains between one and four planes (XG_PLANE_LAYOUT), and each plane contains one or more mip levels (XG_MIPLEVEL_LAYOUT).  

The following members of these three layout structures are of interest when computing Xbox Series X&#124;S texture layouts.

### XG_RESOURCE_LAYOUT
* SizeBytes is the total size of the image, including all planes.
* BaseAlignmentBytes is the base alignment of the image. Each plane may have its own alignment value, but XG_RESOURCE_LAYOUT::BaseAlignmentBytes is the maximum alignment of all of the planes.
* MipLevels is the number of mip levels present in the image. In most cases, only one of the planes can contain more than one mip level, in the case of a mipmapped texture.

### XG_PLANE_LAYOUT
* Usage is what the plane is for&mdash;"DEFAULT", "DEPTH", or "STENCIL" for the primary surface (samples or texels); "HTILE", "FMASK", "CMASK", or "DELTA_COLOR_COMPRESSION" for compression metadata; and "LUMA" or "CHROMA" for two-plane multimedia format images.
* SizeBytes is the total size of the plane, including all array slices.
* SliceSizeBytes is the total size of a single mip chain, which comprises one array slice.
* StandardMipCount is the number of mip levels that aren't part of the mip tail.
* MipTailMipCount is the number of mip levels that are part of the mip tail.


### XG_MIPLEVEL_LAYOUT
* SizeBytes is the size of this mip level.
* OffsetBytes is the offset of this mip level from the base of the mip chain.
* Slice2DSizeBytes will be equivalent to SizeBytes for 2D (array) textures, and will be the size of one depth slice for 3D textures.
* PaddedWidthElements, PaddedHeightElements, and PaddedDepthOrArraySize are the dimensions of the mip level, in texel elements, padded to the block size corresponding to the chosen swizzle mode. Remember that BC compression blocks are one texel element and 4 &#215; 4 texels.
* IsMipTail is 1 if this mip level is part of the mip tail, and 0 if the mip level isn't part of the mip tail.

#### Xbox Series X&#124;S Hardware Notes for XG_MIPLEVEL_LAYOUT
* SizeBytes will reflect the size of just one slice in an array texture with multiple slices. For volume textures, SizeBytes will reflect the size of all "depth slices", but they may not be contiguous in memory.
* OffsetBytes will reflect the offset of this mip level in the first array slice. To compute the offset to this mip level in slices 1-n, add OffsetBytes to the plane layout's SliceSizeBytes multiplied by the slice index. 
* Note that for volume textures, each mip level may not be contiguous in memory. To determine the ranges of memory occupied by a volume mip level, use PlaneLayout.SliceSizeBytes * DepthSliceIndex + MipLayout.OffsetBytes for the start offset of each range, and StartOffset + MipLayout.SliceSizeBytes * MipLayout.SliceDepthElements for the end offset of each range. The number of depth slices for a mip level is the mip depth divided by MipLayout.SliceDepthElements.

## Swizzle modes

Similar to Xbox One, each image descriptor, render target, and depth/stencil target can select one of 32 different texture tiling patterns, known as *swizzle modes* on Xbox Series X&#124;S and *tile modes* on Xbox One. However, the similarity ends there, because the construction of each pattern on Xbox Series X&#124;S is quite different from Xbox One. Other than linear layout, there are no common texture tiling patterns between Xbox Series X&#124;S and Xbox One.

Each swizzle mode on the Xbox Series X&#124;S GPU has several attributes, which are indicated in the name of the swizzle mode.

1. **Block size:** The fundamental unit size of the tiling pattern, specified as a number of bytes. The block size can be 256 bytes, 4 KB, 64 KB, "variable" (512 KB or 128 KB), or linear.
2. **Microtiling pattern:** The layout of texel elements within the blocks. The microtiling patterns include "S", "D", "R", and "Z". For some element sizes, the S and D patterns are identical. The linear swizzle mode doesn't have microtiling.
3. **Pipe XOR mode:** Whether texel addressing uses pipe bits in an XOR swizzle operation. The XOR settings include "X", "T", and no pipe XOR. All swizzle modes with pipe XOR (either "X" or "T") have swizzle patterns that are specific to hardware configuration (Anaconda vs Lockhart), so care must be taken when swizzling offline. The "X" pipe swizzle spans multiple blocks, while the "T" pipe swizzle is constrained within each block. 

The following table describes the 32 different swizzle modes, what they are currently used for, and whether rendertarget views, depth stencil views, and volume textures are allowed.

<table>
<tr>
<th>Name</th>
<th>Notes</th>
<th>RTV allowed</th>
<th>DSV allowed</th>
<th>3D allowed</th>
</tr>

<tr>
<td>LINEAR</td>   
<td>Linear layout, used for all 1D textures</td>
<td>Non-MSAA</td>   
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>256B_S</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>256B_D</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>256B_R</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_Z</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_S</td>
<td>Default swizzle mode for ordinary textures</td>
<td>Non-MSAA</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>4KB_D</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_R</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_Z</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_S</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>64KB_D</td>
<td>Default swizzle mode for tiled resources</td>
<td>Non-MSAA</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_R</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_Z</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_S</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_D</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_R</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_Z_T</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_S_T</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>64KB_D_T</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_R_T</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_Z_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_S_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>4KB_D_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>4KB_R_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>64KB_Z_X</td>
<td>Required swizzle mode for depth stencil targets and FMASK compression metadata surfaces</td>
<td>Non-MSAA</td>
<td>Yes</td>
<td>Yes</td>
</tr>
<tr>
<td>64KB_S_X</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>64KB_D_X</td>
<td></td>
<td>Non-MSAA</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>64KB_R_X</td>
<td>Default swizzle mode for render targets and UAVs; required for MSAA render targets</td>
<td>Yes</td>
<td>No</td>
<td>Yes</td>
</tr>
<tr>
<td>VAR_Z_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_S_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_D_X</td>
<td></td>
<td>No</td>
<td>No</td>
<td>No</td>
</tr>
<tr>
<td>VAR_R_X</td>
<td></td>
<td>Yes</td>
<td>No</td>
<td>No</td>
</tr>
</table>

## Additional swizzle mode notes

The Xbox Series X&#124;S GPU defines block size in units of bytes, not texel elements. This means that as the texel element size in bytes goes up, less texels are present in each block. This is in contrast to the Xbox One GPU, which established the primary block size as 8 &#215; 8 texel elements, regardless of the element size.

Because the block size stays fixed in bytes, the swizzle patterns "S", "D", "R", and "Z" are interpreted differently for various element sizes. Additionally, the swizzle patterns are completely different between 2D textures and 3D textures.

## See also

[Graphics](gc-graphics-toc.md)