---
author: sdgmiller
title: "D3D12XBOX_MSAA_PARAMETERS (Xbox One family)"
description: "Controls the settings in the depth block for multisampling antialiasing (MSAA)."
kindex: D3D12XBOX_MSAA_PARAMETERS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_MSAA_PARAMETERS (Xbox One family)  

Controls the settings in the depth block for multisampling antialiasing (MSAA).   

## Syntax  
  
```cpp
typedef struct D3D12XBOX_MSAA_PARAMETERS {  
    union  
    {  
        struct   
        {  
            UINT NumSamplesMsaaLog2 : 3;  
            UINT MaxSampleDistanceInSubpixels : 4;  
            UINT NumSamplesMsaaExposedToPSLog2 : 3;  
            UINT DetailToExposedMode : 2;  
            UINT ApplyMaskAfterCentroid : 1;  
        };  
        UINT Dword0;  
    };  
    union  
    {  
        struct   
        {  
            UINT MaxAnchorSamplesLog2 : 3;  
            UINT NumSamplesForPSIterationLog2 : 3;  
            UINT NumSamplesForMaskExportLog2 : 3;  
            UINT NumSamplesForAlphaToMaskLog2 : 3;  
            UINT HighQualityIntersections : 1;  
            UINT Reserved0 : 1;  
            UINT InterpolateCompZ : 1;  
            UINT InterpolateSrcZ : 1;  
            UINT StaticAnchorAssociations : 1;  
            UINT Reserved1 : 1;  
            UINT Over-rasterizationAmount : 3;  
            UINT EnablePostZOver-rasterization : 1;  
        };  
        UINT Dword1;  
    };  
} D3D12XBOX_MSAA_PARAMETERS  
```
  
### Members  
  
*NumSamplesMsaaLog2*  
Type: UINT  
  
Specifies the number of samples to be used for MSAA sampling. The value is expressed as log2; that is, 0 = one sample, 1 = two samples, 2 = four samples, and so on.  
  
*MaxSampleDistanceInSubpixels*  
Type: UINT  
  
Specifies the maximum distance, in 1/16 subpixels, between the pixel center and the outermost subpixel sample. When not antialiasing, set to 0.  
  
*NumSamplesMsaaExposedToPSLog2*  
Type: UINT  
  
Specifies the number of samples the pixel shader can see from the primitive's coverage in the pixel.  
  
*DetailToExposedMode*  
Type: UINT  
  
Specifies the mode to be used during conversion from a higher **NumSamplesMsaaLog2** to **NumSamplesMsaaExposedToPSLog2**:  

| Value | Description |  
| --- | --- |  
| 0 | Mask off higher samples. If the result is empty, OR the upper bits down into lower samples. |  
| 1 | Mask off higher samples. |  
| 2 | OR the higher samples down into lower samples. |  
| 3 | Reserved; do not use. |  
  
  
*ApplyMaskAfterCentroid*  
Type: UINT  
  
Specifies whether the MSAA mask is to be applied before or after the centroid determination.  
  
*Dword0*  
Type: UINT  
  
Reserved.  
  
*MaxAnchorSamplesLog2*  
Type: UINT  
  
Specifies the highest number of anchor samples that the CB is allowed to use. To limit the need for the CB to discard non-anchored fragments after they're created, set this to the minimum allocated number of samples of the DB surfaces.  
  
*NumSamplesForPSIterationLog2*  
Type: UINT  
  
Specifies the number of samples to be iterated across when per-sample execution is enabled, thus setting the amount of super-sampling. Typically, this is the number of app-exposed samples. Values greater than the depth surface samples are not supported.  
  
*NumSamplesForMaskExportLog2*  
Type: UINT  
  
Specifies the number of samples to be used for shader mask exports.  
  
*NumSamplesForAlphaToMaskLog2*  
Type: UINT  
  
The number of samples of quality that are generated for alpha to mask.  
  
*HighQualityIntersections*  
Type: UINT  
  
If this member is not set, then all fully covered tiles run through the detail walker at the tile rate. Only later would they slow down to the DB's surface rate, if it exists and if the depth test results are not known; alternatively, they'd slow down to the pixel rate if the shader executes. 

Setting this member will speed up only the fully covered tiles that have known Z-test results. It will still allow tiles that have potential Z-intersections to run at the detail rate and, therefore, get AAed intersections. 

For best quality, use with INTERPOLATE_COMP_Z.  
  
*Reserved0*  
Type: UINT  
  
Reserved.  
  
*InterpolateCompZ*  
Type: UINT  
  
Allows unanchored samples to interpolate a unique Z from compressed Z Planes. Creates nice AAed intersections on the first intersection, per pixel. Introduces latency-dependent results.  
  
*InterpolateSrcZ*  
Type: UINT  
  
Forces unanchored samples to interpolate a unique source Z even when the destination Z is not compressed, for a smoother intersection even with an uncompressed Z. Might cause blending with ZFUNC==EQUALS on an uncompressed Z to fail due to a comparison against non-interpolated destination Z. Likely will never be set, except for experimentation.  
  
*StaticAnchorAssociations*  
Type: UINT  
  
Forces replicated destination data to always come from the statically associated anchor sample, as opposed to trying to pull destination data from the nearest anchor sample that's inside the primitive. When set, might cause additional coherency stalls and a degradation of quality for abutting triangles.  
  
*Reserved1*  
Type: UINT  
  
Reserved.  
  
*Over-rasterizationAmount*  
Type: UINT  
  
Log2 of the number of times to reduce the sample mask for over-rasterization.  
  
*EnablePostZOver-rasterization*  
Type: UINT  
  
Enables over-rasterization in PostZ: that is, after the shader.  
  
*Dword1*  
Type: UINT  
  
Reserved.  
  
## Remarks  
  
This structure is used by [RSSetMSAAParametersX](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_rssetmsaaparametersx.md).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

