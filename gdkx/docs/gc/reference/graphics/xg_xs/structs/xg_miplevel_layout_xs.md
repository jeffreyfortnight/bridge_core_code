---
author: sdgmiller
title: "XG_MIPLEVEL_LAYOUT (Xbox Series consoles)"
description: "Describes a single mip level in the hardware layout of a texture."
kindex: XG_MIPLEVEL_LAYOUT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_MIPLEVEL_LAYOUT (Xbox Series consoles)  

Describes a single mip level in the hardware layout of a texture. Note that some of these members refer to attributes of only the mip within the first slice in an array texture with mip levels.

## Syntax  
  
```cpp
typedef struct XG_MIPLEVEL_LAYOUT {  
    UINT64 SizeBytes;  
    UINT64 OffsetBytes;  
    UINT64 Slice2DSizeBytes;  
    UINT32 PitchPixels;  
    UINT32 PitchBytes;  
    UINT32 AlignmentBytes;  
    UINT32 PaddedWidthElements;  
    UINT32 PaddedHeightElements;  
    UINT32 PaddedDepthOrArraySize;  
    UINT32 WidthElements;  
    UINT32 HeightElements;  
    UINT32 WidthPixels;  
    UINT32 HeightPixels;  
    UINT32 DepthOrArraySize;  
    UINT32 SampleCount;  
    XG_SWIZZLE_MODE SwizzleMode;  
    UINT64 BankRotationAddressBitMask;  
    UINT64 BankRotationBytesPerSlice;  
    UINT32 SliceDepthElements;  
    UINT32 IsMipTail;  
    UINT32 MipTailOffsetElementsX : 11;
    UINT32 MipTailOffsetElementsY : 11;
    UINT32 MipTailOffsetElementsZ : 10;    
} XG_MIPLEVEL_LAYOUT  
```
  
### Members  
  
*SizeBytes*  
Type: UINT64  
  
The size in bytes of this mip level. SizeBytes will reflect the size of this mip level in just one slice in an array texture with multiple slices. For volume textures, SizeBytes will reflect the cumulative size of all "depth slices" of this mip level, but they may not be contiguous in memory.
  
*OffsetBytes*  
Type: UINT64  
  
OffsetBytes will reflect the offset of this mip level in the first array slice. To compute the offset to this mip level in slices 1-n, add OffsetBytes to the plane layout's SliceSizeBytes multiplied by the slice index. 
  
*Slice2DSizeBytes*  
Type: UINT64  
  
Slice2DSizeBytes will be equivalent to SizeBytes for 2D (array) textures, and will be the size of one depth slice for 3D textures. 
  
*PitchPixels*  
Type: UINT32  
  
The pitch of this mip level in pixels.
  
*PitchBytes*  
Type: UINT32  
  
The pitch of this mip level in bytes.
  
*AlignmentBytes*  
Type: UINT32  
  
The alignment of this mip level in bytes. This is equal to the swizzle mode block size for standard mip levels, and will be 256 bytes for packed mip tail mip levels.
  
*PaddedWidthElements*  
Type: UINT32  
  
The padded width of the mip level, in elements. Note that for some formats, an element may be more than one pixel wide and/or tall.
  
*PaddedHeightElements*  
Type: UINT32  
  
The padded height of the mip level, in elements.
  
*PaddedDepthOrArraySize*  
Type: UINT32  
  
The padded depth or array size of the mip level.
  
*WidthElements*  
Type: UINT32  
  
The width of the mip level, in elements.
  
*HeightElements*  
Type: UINT32  
  
The height of the mip level, in elements.
  
*WidthPixels*  
Type: UINT32  
  
The width of the mip level, in pixels.
  
*HeightPixels*  
Type: UINT32  
  
The height of the mip level, in pixels.
  
*DepthOrArraySize*  
Type: UINT32  
  
The depth or array size of the mip level.
  
*SampleCount*  
Type: UINT32  
  
The number of samples.
  
*SwizzleMode*  
Type: [XG_SWIZZLE_MODE](../enums/xg_swizzle_mode.md)  
  
The swizzle mode of the mip level.
  
*BankRotationAddressBitMask*  
Type: UINT64  
  
The bit mask corresponding to where bank rotation can be applied to the texture's base address. If bank rotation is not supported, this value will be 0.
  
*BankRotationBytesPerSlice*  
Type: UINT64  
  
The number of bytes of bank rotation applied to each slice's base address, when a bank rotated array texture resource is bound as a render target.
  
*SliceDepthElements*  
Type: UINT32  
  
For volume textures, the depth of a volume slice in elements. Volume texture mip levels may consist of more than one volume slice.
  
*IsMipTail*  
Type: UINT32  
  
Zero if this mip level is not part of the packed mip tail.  One if this mip level is part of the packed mip tail.
  
*MipTailOffsetElementsX*  
Type: UINT32  
  
If this mip level is a mip tail, describes the x-offset of the mip image location within the mip tail block.  

*MipTailOffsetElementsY*  
Type: UINT32  
  
If this mip level is a mip tail, describes the y-offset of the mip image location within the mip tail block.  

*MipTailOffsetElementsZ*  
Type: UINT32  
  
If this mip level is a mip tail, describes the z-offset of the mip image location within the mip tail block.  


## Remarks  
  
### Volume Texture Mip Levels
Note that for volume textures, each mip level may not be contiguous in memory.

To determine the ranges of memory occupied by a volume mip level, use the following formulas indexed by DepthSliceIndex. The number of depth slices for a mip level is MipLayout.DepthOrArraySize divided by MipLayout.SliceDepthElements.

Start offset of depth slice: PlaneLayout.SliceSizeBytes * DepthSliceIndex + MipLayout.OffsetBytes

End offset of depth slice: StartOffset + MipLayout.Slice2DSizeBytes * MipLayout.SliceDepthElements

Above calculations apply to all non-tail mips. Because tail mips are packed into a single block, their ranges are interleaved and can't be addressed individually. If you apply the calculations to tail mips, you will get the same start and end offsets for all such levels.

## Requirements  
  
**Header:** xg_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[Texture layouts and tiling for Xbox Series X&#124;S](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/scarlett-tex-layouts)

[xg_xs](../gc\reference\graphics\xg_xs/xg_xs_members.md)  

  
  

