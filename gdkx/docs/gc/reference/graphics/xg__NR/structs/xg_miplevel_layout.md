---
author: sdgmiller
title: "XG_MIPLEVEL_LAYOUT (Xbox One family)"
description: "Describes a single mip level in the hardware layout of a texture."
ms.assetid: T:Windows.Xbox.NativeReference.XG_MIPLEVEL_LAYOUT
kindex: XG_MIPLEVEL_LAYOUT structure
ms.author: mattlee
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# XG_MIPLEVEL_LAYOUT structure (Xbox One family)  
Describes a single mip level in the hardware layout of a texture.
<a id="syntaxSection"></a>

   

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
    UINT32 DepthOrArraySize;
    UINT32 SampleCount;
    XG_TILE_MODE TileMode;
    UINT64 BankRotationAddressBitMask;  
    UINT64 BankRotationBytesPerSlice;  
    UINT32 SliceDepthElements;  
} XG_MIPLEVEL_LAYOUT  
```

<a id="ID4EU"></a>

   

### Members  
  
*SizeBytes*  
Type: UINT64  

The size, in bytes. 
  
  
*OffsetBytes*  
Type: UINT64  

The offset, in bytes. 
  
  
*Slice2DSizeBytes*  
Type: UINT64  

The slice 2D size, in bytes.
  
  
*PitchPixels*  
Type: UINT32  

The number of pitch pixels. 
  
  
*PitchBytes*  
Type: UINT32  

The pitch, in bytes. 
  
  
*AlignmentBytes*  
Type: UINT32  

The alignment, in bytes. 
  
  
*PaddedWidthElements*  
Type: UINT32  

The padded number of width elements. 
  
  
*PaddedHeightElements*  
Type: UINT32  

The padded number of height elements. 
  
  
*PaddedDepthOrArraySize*  
Type: UINT32  

The padded depth size or array size. 
  
  
*WidthElements*  
Type: UINT32  

The number of width elements. 
  
  
*HeightElements*  
Type: UINT32  

The number of height elements. 
  
  
*DepthOrArraySize*  
Type: UINT32  

The depth or the array size. 
  
  
*SampleCount*  
Type: UINT32  

The count of samples. 
  
  
*TileMode*  
Type: [XG_TILE_MODE](../enums/xg_tile_mode.md)  

The tile mode as a pointer to an [XG_TILE_MODE](../enums/xg_tile_mode.md) enumeration.  

*BankRotationAddressBitMask*  
Type: UINT64  
  
The bit mask corresponding to where bank rotation can be applied to the texture's base address. If bank rotation is not supported, this value will be 0.  
  
*BankRotationBytesPerSlice*  
Type: UINT64  
  
The number of bytes of bank rotation applied to each slice's base address, when a bank rotated array texture resource is bound as a render target.
  
*SliceDepthElements*  
Type: UINT32  
  
For volume textures and thick tiled array textures, the depth of a slice in elements. Volume texture mip levels may consist of more than one volume slice. 

<a id="remarks"></a>

   

## Remarks  
   
Each mip level comprises a number of contiguous slices in the case of an array or volume texture.  
This structure is used by the [XG_PLANE_LAYOUT](./xg_plane_layout_xs.md) structure.   
  
<a id="requirements"></a>

   

## Requirements  
  
**Header:** xg.h  
  
**Library:** xg_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also  
[xg](../gc\reference\graphics\xg__NR/xg_members.md)  

 


