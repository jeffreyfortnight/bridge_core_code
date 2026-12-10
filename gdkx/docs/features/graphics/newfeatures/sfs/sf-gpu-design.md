---
author: sdgmiller
title: "Sampler Feedback GPU hardware design"
description: "Describes the custom-designed Xbox Series X&#124;S GPU hardware features that implement Sampler Feedback."
kindex:
- SFS, GPU Hardware Design
- Sampler Feedback, GPU Hardware Design
ms.author: mattlee
ms.topic: article
edited: 02/26/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# Sampler Feedback GPU hardware design

The Xbox Series X&#124;S GPU contains two custom-designed hardware features that implement Sampler Feedback. The first feature is the Sampler Feedback itself&mdash;a new mode of operation for texture sampling that queries texture sampling patterns and then writes them out to a special "feedback map" resource. The feedback map resource can select between two different representations that each have unique attributes for various usage scenarios. The second feature is a new texture filtering mode that is specifically designed to filter "MinMip maps," which is used to implement a minimum level of detail (LOD) clamp per region of a texture. This new filtering mode is designed to address visual shortcomings in the existing "MIN reduction" filtering mode.

### Sampler Feedback query and write

The high-level view of the Sampler Feedback query and write operation is as follows.

1. A texture sampling operation is defined by a shader resource view and sampler state for a scene texture, input UV(W) coordinates, and the UV(W) gradients computed by interpolation. In the case of texture sampling in a non-pixel shader stage, a mip level index is provided instead of gradients.
2. The texture addressing hardware computes a texture sampling pattern, which consists of one or more samples that each include absolute texture coordinates and a mip level index.
3. Each texture sample's absolute coordinates are converted into absolute coordinates against the feedback map.
4. The texture sample set is merged together in one of two ways.
5. The merged texture sample set is written to the feedback map by using atomic semantics.

The hardware supports two different representations of the feedback map. Each representation defines the specific operation of the coordinate conversion, merge, and write steps as previously mentioned (steps 3&ndash;5).

The feedback map can be thought of as "paired" to the texture against which the sampling pattern is being computed. The feedback map is generally much smaller than the paired texture, and it must be sized as a power-of-two fraction of the paired texture's dimensions. In other words, the feedback map dimensions must be equal to the computed dimensions of one of the paired texture's mip levels, whether that mip level is present in the paired texture.

**Figure 1.  MinMip feedback map representation**  

![Diagram that represents a MinMip feedback map](sf-minlod-feedback.png)

A MinMip feedback map (as shown in figure 1) is defined as a non-mipped texture that's paired with a texture. It has the same resource dimensionality as the paired texture&mdash;for example, the MinMip feedback map for an array texture with mipmaps is an array texture with one mip. The MinMip feedback map for a volume texture with mipmaps is a volume texture with one mip. Each texel in the MinMip feedback map is a numeric value that represents the largest (lowest value) mip level that was sampled in the paired texture within that region. The MinMip feedback map texels use an 8-bit element format, encoded as a 5.3 unsigned fixed-point value. The size of one MinMip feedback map texel's region is a power-of-two fraction of the dimensions of the paired texture. Commonly, the region size would be chosen as the dimensions of a 64 KB tile in the paired texture or a small multiple thereof.

When the sampler feedback hardware operation writes to a MinMip feedback map, it uses an atomic MIN operation to perform the write. To gather accurate feedback, all the MinMip feedback map texels must be initialized to a large initial value (31.875 encoded as 0xFF) before writing feedback.

**Figure 2.  MipRegionUsed feedback map representation**  

![Diagram that represents a MipRegionUsed feedback map](sf-tile-feedback.png)

A MipRegionUsed feedback map (as shown in figure 2) is defined as a mipped texture that's paired with a texture. It has the same resource dimensionality as the paired texture&mdash;for example, the MipRegionUsed feedback map for an array texture with mipmaps is an array texture with mipmaps. The MipRegionUsed feedback map for a volume texture with mipmaps is a volume texture with mipmaps. Each texel in the MipRegionUsed feedback map is a set of flags that indicates whether that location was sampled in the paired texture within that region. The MipRegionUsed feedback map texels use an 8-bit element format, with the sampled flag recorded in each element. The size of one MipRegionUsed feedback map texel's region is a power-of-two fraction of the dimensions of the paired texture.

When the sampler feedback hardware operation writes to a MipRegionUsed feedback map, it uses an atomic OR operation to perform the write to the sampled flag. To gather accurate feedback, all the MipRegionUsed feedback map texels must be initialized to zero before writing feedback.

<a id="IDhwProgFeedback"></a>

#### Hardware programming for feedback maps

The shader engine in the GPU implements dozens of variants of image sampling instructions, each including or excluding various options such as user-specified gradients and LOD clamping. Sampler Feedback would represent yet another variant of all these existing operations. However, instead of doubling the number of shader opcodes, Sampler Feedback is initiated by using a specially encoded image descriptor known as a *linked resource.* When the linked resource state in the input image descriptor is seen by the texture addressing (TA) hardware, the sampler feedback path is selected instead of the standard texture sampling path.

A linked resource descriptor is constructed by using the following steps.

1. An image descriptor is constructed (or copied) from the specifications of the paired texture, including the paired texture's resource type (for example, 1D, 2D, 2D array, and 3D) and for example, UVW dimensions, and mip and slice count.
2. The descriptor is labeled as a linked resource by setting a flag and selecting the linked resource type (MinMip feedback or MipRegionUsed feedback) in a separate field.
3. The feedback map dimension is stored in a field. It's encoded as power-of-two fractions of the base dimensions. Separate fractions are used for the U dimension and the V or W dimensions.
4. For MinMip feedback maps, the maximum mip level is set to 0 to remove the mip chain.

Feedback maps for the Xbox Series X&#124;S GPU also have the following attributes that are set inside the image descriptor.

1. The image format is R8_UINT for both MinMip and MipRegionUsed feedback maps. The Xbox Series X&#124;S GPU is capable of performing atomic operations on byte values, where previous GPUs were typically restricted to 32-bit atomics. The sampler feedback hardware uses a 5.3 unsigned fixed encoding for MinMip feedback maps.
2. The driver selects the SW_256B_S swizzle mode for feedback maps because it has the smallest alignment restrictions and is best suited for small textures like feedback maps.

By using the linked resource descriptor design, Sampler Feedback can use all the existing image sampling shader opcodes without modification. Additionally, using this encoding, only one image descriptor is needed to reference two different textures (the paired texture and the feedback map texture), which reduces register pressure in the shader.


#### Sampler Feedback hardware restrictions

Sampler Feedback has the following hardware restrictions.

1. No support for non-zero integer texel offsets
2. No support for multisample antialiasing (MSAA) texture 2D images
3. No support for unnormalized coordinates
4. No support for Gather sample operations


### MinMip map filtering

Sampler Feedback for Streaming (SFS) introduces the concept of the "MinMip map," which provides a per-region minimum LOD clamp for a tiled texture, so that sampling from that texture during scene rendering can be clamped to the resident set of tiles. Each element in the MinMip map represents a region of UV space within a tiled texture, and the value represents the LOD index of the largest mip level, which is fully resident across that entire region.

A MinMip map (as shown in figure 3) is used as part of a dependent texture fetch when sampling from a tiled resource. The MinMip map is sampled with the MinMip map filter and the texture UV(W) coordinates, resulting in a filtered result: a MinMip clamp value for those UV(W) coordinates. The MinMip clamp value is then used to sample from the tiled texture, using the per-pixel clamp form of the texture sampling method.

**Figure 3.  MinMip map representation**  
![Diagram that represents a MinMip map](sf-minlod.png)


#### Hardware filter design

The Xbox Series X&#124;S GPU includes a new modified bilinear filter that was designed specifically to filter MinMip maps, and to succeed the "MIN reduction" filter introduced with Direct3D 11 Tiled Resources. This new filter incorporates a MIN operation that moves the bilinear transition between adjacent texels into the region of the texel of lesser value. Additionally, the filter has configurable slope and offsets that adjust the visual look of the filter.




> More details will be added to this section in a future release.


#### Hardware programming for MinMip map filtering

The MinMip filter is programmed into the hardware with a combination of a modified image descriptor for the MinMip map and a modified sampler state that contains the filter slope and offset values.

The modified image descriptor is a "linked resource" image descriptor that's constructed similarly to the MinMip feedback map image descriptor, previously detailed in the [Hardware programming for feedback maps](#IDhwProgFeedback) section. The descriptor must be constructed with the tiled texture dimensions, while the MinMip map dimensions are specified as a power-of-two fraction of the tiled texture dimensions.

The sampler state includes new fields that specify the MinMip filter slope and offset values, in both the U and the V directions. For volume MinMip map filtering, the U slope/offset from the sampler descriptor is used for both the U and the V directions, while the V slope/offset from the sampler descriptor is used for the W direction.

The slope of the filter can be selected from the following 8 values: 2.5, 3, 4, 5, 8, 16, 32, 64.

The offset of the filter can be selected from the following 6 values: 1/4, 1/8, 1/16, 1/32, 1/64, 1/128.

The slope increases the visual sharpness of the filter. Higher values give a sharper appearance. The offset value moves the endpoint of the filter away from the boundary between adjacent elements in the MinMip map.

The filter offset is used to ensure that the four-sample filter kernel that's used to sample the MinMip map doesn't include values from across the texel boundary that may represent mip levels that aren't resident. The offset value should be chosen by using the formula 1/(2^(MaxLOD &ndash; MinLOD + 1)), where MaxLOD and MinLOD represent the largest difference in LOD values that are expected across a texel boundary in the MinMip map. For example, if the MinMip map contains values of 5.0 to represent residency of mip level 5, and potentially a value of 0.0 could be introduced adjacent to a value of 5, the offset value should be chosen as (1/(2^(5 &ndash; 0 + 1))), or 1/64.

## See also

[Sampler Feedback Direct3D 12 API preview](./sf-api-design.md)

[Why Sampler Feedback](./why-sf.md)

[Sampler Feedback overview (preview)](sf-overview.md)

