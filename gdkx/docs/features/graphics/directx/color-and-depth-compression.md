---
author: sdgmiller
title: "Color and depth compression"
description: "This section describes the low level render target color compression and decompression formats used by the graphics hardware."
kindex:
- Color and depth compression
- glossary, Color and depth compression
- terminology, Color and depth compression
- color compression
ms.topic: article
edited: 06/27/2019
ms.date: '08/01/2022'
permissioned-type: private
---


# Color and depth compression
This topic describes the low-level render target color compression and decompression formats that are used by the graphics hardware.   
   *  [Graphics pipeline](#ID4EY)  
   *  [Terminology for color compression](#ID4ELB)  
   *  [The color block](#ID4ECE)  
   *  [Color compression](#ID4EMF)  
   *  [Color compression scheme](#ID4EVF)  
   *  [Enhanced quality antialiasing (EQAA)](#ID4EJG)  
   *  [Feature compatibility](#ID4EUG)  
   *  [APIs for color compression](#ID4E5G)  
   *  [Performance and debugging](#ID4ESBAC)  


<a id="ID4EY"></a>



## Graphics pipeline  


The following diagram shows the logical graphics pipeline. The depth and color blocks are the last two logical operations before render output.   
 ![Logical graphics pipeline](logical_graphics_pipeline.png)   

Texture compression formats are handled differently from color and depth. For more information, see [Native resource management for Xbox One](./native-resource-management.md).

<a id="ID4ELB"></a>



## Terminology for color compression  


The following are common terms used when describing compression systems.   


| Term | Description |
| --- | --- |
| CMask | Data for tile level color compression. |
| FMask | Data for quad level color compression. |
| Quad | A 2 &#215; 2 group of pixels. |
| Tile | An 8 &#215; 8 group of pixels, or 4 &#215; 4 group of quads. |
| Fragment | One sample of a compressed pixel. |
| Resolve | Produce a single sample surface from a multisample surface using a pixel-aligned box filter. |
| MRT | Multiple render targets. Multiple surfaces that can be rendered to in a single state. They're sometimes overloaded for special functions (for example, resolve and dual-source blending). Performance is expected to fall off linearly with the number of MRTs, although there are many factors that may make performance worse than linear. Such performance-limiting factors include memory controller bandwidth efficiency, and reduction in the cache's ability to take advantage of spatial locality as the cache size in pixels reduces linearly with the number of MRTs. |
| ROP | Raster operation. A bit-by-bit logical operation performed on the source color, the destination color, and a user-defined field. An ROP is a bitwise operation that uses the source and destination color to change the color written to memory. The standard ROP3 is a function of destination, source, and a brush. The destination is the contents of the render target in formatted form. The source is the formatted shader output color when not blending, or the formatted blender output when blending. In the color block, the brush is identical to the source. |
| MSAA | Multisample antialiasing. A technique to reduce geometry aliasing by storing more depth information than required for rendering. Without compression, there's a unique fragment color value per sample. |
| EQAA | Enhanced quality antialiasing. A version of MSAA that utilizes fewer stored fragments than sample positions, potentially giving higher quality images for a given memory footprint. |


<a id="ID4ECE"></a>



## The color block  


The color block is responsible for transferring the pixel shader color data output to memory. This process includes managing MSAA compression, color blending, color formatting, ROP, and writing to memory.   


The color block allows the shader output color for a pixel (source color, CS) to be combined with the current color in the render target for that pixel (destination color, CD) using blending factors (BF(S,D)) and a specified combination function. The general equation for this blending is known as the *blend equation*.   

```cpp
NewDestinationColor = CombinationFunction(BFS*CS, BFD*CD)  
```


The color block is responsible for converting the shader output color that's formatted as either UINT32, SINT32, FP32, or FP16 to the render target format. Only uint->uint, sint->sint, unorm->unorm, snorm->snorm, and FP->non-int conversions are supported. The shader outputs UINT32, SINT32, and FP32. The shader system converts FP32 to FP16 or U/SNORM16 as appropriate for performance reasons.   


The color block supports a number of special features:   

   *  A special blending mode called *dual-source blending*. While most blend factors are a function of the source color, destination color, or the blend constant color, dual-source blending uses a second shader output color (assigned to MRT1) as the blend factors. The source color in the blend equation is taken from MRT0.   
   *  2x, 4x, and 8x MSAA. There are several MSAA-specific features in the color block such as a hardware resolve of any blendable surface by using a box filter (averaging the subsamples of a pixel to get the final color of the pixel), and color compression (described in the following section).   
   *  A gamma-corrected frame buffer using the format 8_8_8_8 sRGB.   
   *  Fast clearing of the color surface. This is achieved by only clearing the CMask bits that are associated with each tile in the surface. As quads are drawn to fast-cleared tiles, the color block has special hardware to post-fill the parts of the tiles that weren't touched. <br/>A fast-cleared render target might need to have its clear color written to tiles not intersecting with geometry rendered post-clear at the time the render surface is to be read. This is known as *fast clear eliminate*. Effectively, the areas cleared in the CMask need to be replicated as clear on the main surface. <br/>  



The color block is implemented as a three-stage pipeline.   

   1. CMask cache manages tile level compression information.  
   1. FMask cache manages quad level compression information.  
   1. Color cache and blender perform pixel updates.  


<a id="ID4EMF"></a>



## Color compression  


Multisample antialiasing (MSAA) is a method to reduce visual artifacts caused by the limited resolution of pixels. In MSAA, each pixel's final value is determined by 2, 4, or 8 color samples taken within the pixel. Each of these samples receives the same color from the pixel shader, but each sample is depth-tested separately. This results in finer-grained detail for geometry edges. Multisampled pixels have larger memory and processing requirements than single-sampled pixels, which is why a color compression scheme is implemented.   


Color compression is a lossless, per-pixel scheme where the goal is to save memory bandwidth and to minimize the amount of clock cycles required to operate on a multi-sampled pixel. In 8xMSAA (8 samples per pixel), each pixel potentially requires 8x the memory bandwidth and 8x the processing power of a simple single-sample pixel. Typically, the samples of a pixel are very redundant, with the samples of a pixel only containing one or two unique color values. Rarely do all the samples of an 8xMSAA pixel have 8 unique values. High disparity in the samples isn't impossible. It can occur in a scene with finely tessellated geometry, or it could happen just by chance. The goal of the compression scheme is to take advantage of the sample redundancy in a typical scene.   

<a id="ID4EVF"></a>



## Color compression scheme  


To compress an MSAA pixel, advantage is taken of redundancy by only storing each unique color once. For example, in 8xMSAA, the 8 samples could look like the colors seen in the following table. There are only three unique colors, but currently they are taking the space of 8.   
 ![Three unique colors taking the space of eight](fmask_sample.png)   

The lowest level of compression, called *FMask compression*, removes this redundancy by giving each sample of a pixel a pointer. The pointer tells the compression scheme which sample contains the actual color of this sample. An 8xMSAA pointer is only 3 bits, while 4xMSAA and 2xMSAA are 2 and 1 bits, respectively. As the previous table shows, this reduces the amount of necessary color data. Because we must always be able to have a pixel with the maximum amount of unique sample colors, the compression scheme doesn't reduce the memory footprint. Instead, the compression scheme allows us to save memory bandwidth by only reading/writing sample locations that are pointed to by at least one FMask pointer. In the previous table, we have gone from reading/writing 8 colors to reading/writing only 3. Additionally, any color block operations (such as blending or ROP) only operate on 3 colors instead of 8 as shown in the following tables.   
 ![FMask memory and color memory](fmask_pointers.png)   

The compression scheme also implements a higher level of compression called *CMask compression*. In the previous table, although we save bandwidth with less color data, we still have to read in 8 FMask pointers per pixel. CMask compression saves memory bandwidth by minimizing the amount of pointer data read in. In the common case, there is only 1 or 2 unique pointers. The CMask is a four-bit value encoding which regions are fast cleared and how many bit planes need to be loaded for a given tile. There is 1 bit of fast-clear data per region. A value of 0 means that it's fast cleared. There's a two-bit encoding of how many bit planes need to be loaded for a given tile as shown in the following table.   
 ![CMask bit planes](cmask_bitplanes.png)  
<a id="ID4EJG"></a>



## Enhanced quality antialiasing (EQAA)  


Enhanced quality antialiasing (EQAA) is lossy compression for antialiasing. It's an extension of the lossless color compression algorithm. The color storage is reduced so that there isn't enough storage to have a unique color per sample. Most of the time, a pixel has only a small number of unique colors. FMask can map these to cover the entire pixel. For EQAA, the color block supports up to 16 samples. The color block doesn't support 16 samples for normal MSAA due to the excessive memory footprint.   


The color block doesn't attempt to guess or interpolate colors. When it can't determine what a color should be or can't afford to store it, the color block marks the corresponding sample as unknown in FMask.   


Rendering for EQAA happens as it normally does in MSAA but is subject to the limitations that only a certain number of samples are correct. There's a limit to the number of samples per surface.   

<a id="ID4EUG"></a>



## Feature compatibility  


The following table shows the allowed combination of operations in the color block.   
 ![Allowed combinations of operations in the color block](cb_features.png)  
<a id="ID4E5G"></a>



## APIs for color compression  


MSAA, EQAA, FMask, and CMask are referenced from a number of APIs, structures, and enums. The XG library provides a layout for the FMask and CMask settings. For more information, see [ID3D12Device::CreateComponentPlacedResourceX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12device/methods/id3d12device_createcomponentplacedresourcex).   


Note that calls to [ID3D12GraphicsCommandList::RSSetMSAAParametersX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_rssetmsaaparametersx) or [ID3D12GraphicsCommandList1::SetSamplePositions](/windows/desktop/api/d3d12/nf-d3d12-id3d12graphicscommandlist1-setsamplepositions) should include complete MSAA state settings.   


Also note that high-level shader language (HLSL) intrinsics to get the number of samples and sample positions return incorrect sample positions when these APIs are used.   


For more information, see the fields and remarks for the following structures and enums:   

   *  [D3D12XBOX_MSAA_SAMPLE_LOCATIONS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_msaa_sample_locations)  
   *  [D3D12XBOX_MSAA_CENTROID_PRIORITIES](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_msaa_centroid_priorities)  
   *  [D3D12XBOX_MSAA_PARAMETERS](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/structs/d3d12xbox_msaa_parameters)  


<a id="ID4ESBAC"></a>



## Performance and debugging  


The PIX tool has a number of specific tests for MSAA performance. For more information, see [Dr. PIX](../../../tools/tools-console/pix/gpu/pix-drpix.md).   


There are many counters, starting with CB_PERF_SEL_CM_FC_TILE_VALID_READY, that reference the FMask and CMask operations. For more information, see [PIX Table of Hardware Counters](../../../tools/tools-console/pix/gpu/pix-table-of-hardware-counters.md).   

<a id="ID4EDCAC"></a>



## See also  

[CMask decoding](../overviews/cmask-decoding.md)


