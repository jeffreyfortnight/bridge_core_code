---
author: sdgmiller
title: "D3D12XBOX_PRT_LOD_REPORT_DESC (Xbox Series consoles)"
description: "Specifies the destination memory location and size for a PRT LOD report written by the GPU, as well as parameters controlling how the sample counters are reset as part of report generation."
kindex: D3D12XBOX_PRT_LOD_REPORT_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRT_LOD_REPORT_DESC (Xbox Series consoles)  

Specifies the destination memory location and size for a PRT LOD report written by the GPU, as well as parameters controlling how the sample counters are reset as part of report generation.

## Syntax  
  
```cpp
struct D3D12XBOX_PRT_LOD_REPORT_DESC
{
    UINT DestinationSizeBytes;
    D3D12_GPU_VIRTUAL_ADDRESS DestinationAddress;

    union
    {
        struct
        {
            UINT : 2;
            UINT ReportingInterval : 8;
            UINT ResetCount : 8;
            UINT ForceReset : 1;
            UINT ReportAndReset : 1;
            UINT : 12;
        };

        UINT Parameters;
    };
};
```
  
### Members  
  
*DestinationSizeBytes*  
Type: UINT
  
The size of the report buffer, in bytes.  The size must conform to the formula N * 2 KB + 64 bytes, where N is at least 2. The value of N defines the amount of multiple buffering (i.e. N of 2 is double buffered, N of 3 is triple buffered).
  
*DestinationAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The graphics virtual address of the report memory. This value must be 64 byte aligned. It is recommended to place the PRT LOD report in a graphics memory type that is designed for CPU readback, such as XALLOC_MEMTYPE_GRAPHICS_CACHEABLE or XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED.

*ReportingInterval*  
Type: UINT

A nonzero value enables automatic report generation based on a timer. If this value is nonzero, then the PRT LOD hardware will automatically generate a report at a fixed interval, defined by ReportingInterval multiplied by 100,000 clock cycles.

*ResetCount*  
Type: UINT  

Number of samples taken without resetting counters.  
0 - Reset on every sample.  
1-255 - Number of samples without reset.  

*ForceReset*  
Type: UINT

Reset counters in the hardware on the next sample.

*ReportAndReset*  
Type: UINT  

Trigger a report and reset counters.
If set this triggers a reset and causes the counters to be copied to the next location in the memory buffer, if and only if ReportingInterval == 0, otherwise it is ignored.

## Remarks  
  
This struct is the input for the [ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md) API.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12GraphicsCommandList6::WritePRTLODStatisticsX](../interfaces/ID3D12GraphicsCommandList6/methods/id3d12graphicscommandlist6_writeprtlodstatisticsx.md)  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

