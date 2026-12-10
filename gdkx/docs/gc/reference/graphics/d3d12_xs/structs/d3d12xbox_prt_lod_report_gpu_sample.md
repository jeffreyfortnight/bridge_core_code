---
author: sdgmiller
title: "D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE (Xbox Series consoles)"
description: "Specifies the destination memory location and size for a PRT LOD report written by the GPU, as well as parameters controlling how the sample counters are reset as part of report generation."
kindex: D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE (Xbox Series consoles)  

Defines the hardware layout of each 8-byte sample written by the GPU as part of a PRT LOD report.

## Syntax  
  
```cpp
struct D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE
{
    union
    {
        struct
        {
            UINT64 ClampedCount : 24;
            UINT64 CounterID : 8;
            UINT64 MinLODCount : 24;
            UINT64 MinLOD : 4;
            UINT64 Zero : 4;
        };

        UINT64 Value;
    };
};
```
  
### Members  
  
*ClampedCount*  
Type: UINT64
  
The number of samples generated against this resource that were clamped by the resource and/or sampler min LOD clamps and would otherwise have used a lower mip LOD.
  
*CounterID*  
Type: UINT64
  
The sample's 8 bit counter ID, which corresponds to the PRT LOD counter ID assigned to one or more shader resource view descriptors by the [ID3D12Device8::SetShaderResourceViewPRTLODIndexX](../interfaces/ID3D12Device8/methods/id3d12device8_setshaderresourceviewprtlodindexx.md) API.
  
*MinLODCount*  
Type: UINT64
  
The number of samples at the minimum mip LOD generated against this resource.
  
*MinLOD*  
Type: UINT64
  
The minimum mip LOD value recorded for any sample generated against this resource, before clamping is applied.
  
*Zero*  
Type: UINT64
  
Will be zero.
  
## Remarks  
  
This struct is written by the GPU as part of the output of the [ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md) API.

To interpret this sample for the purposes of texture streaming, look for nonzero values in the ClampedCount field.  This indicates that scene rendering desired a more detailed (lower) mip LOD value than what was allowed by the min LOD clamps currently in place.  Then look at the MinLOD value, which indicates the level to which mip LODs should be populated (and the min LOD clamps set to encompass).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md)  
[ID3D12Device8::SetShaderResourceViewPRTLODIndexX](../interfaces/ID3D12Device8/methods/id3d12device8_setshaderresourceviewprtlodindexx.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

