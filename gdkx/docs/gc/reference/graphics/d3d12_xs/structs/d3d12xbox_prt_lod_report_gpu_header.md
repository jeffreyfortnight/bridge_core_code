---
author: sdgmiller
title: "D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER (Xbox Series consoles)"
description: "Defines the hardware layout of the 8-byte header written by the GPU as part of a PRT LOD report."
kindex: D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER (Xbox Series consoles)  

Defines the hardware layout of the 8-byte header written by the GPU as part of a PRT LOD report.

## Syntax  
  
```cpp
struct D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER
{
    union
    {
        struct
        {
            UINT64 : 5;
            UINT64 SampleOffset : 27;
            UINT64 NumSamplesWithoutReset : 8;
            UINT64 : 23;
            UINT64 Reset : 1;
        };

        UINT64 Value;
    };
};
```
  
### Members  
  
*SampleOffset*  
Type: UINT64
  
Indicates the location, in 32-byte increments, of the first sample written by the most recent report.  For example, if SampleOffset is 2, then the first sample is located 64 bytes from the base address of the report buffer.
  
*NumSamplesWithoutReset*  
Type: UINT64 
  
Indicates the number of samples that contain valid data (that is, one or more image descriptors were enabled for PRT LOD tracking with a 0-255 counter ID).

*Reset*  
Type: UINT64

This value will be 1 if the sample counts in the hardware were reset when this report was generated.

## Remarks  
  
This struct is written by the GPU as part of the output of the [ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md) API.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

