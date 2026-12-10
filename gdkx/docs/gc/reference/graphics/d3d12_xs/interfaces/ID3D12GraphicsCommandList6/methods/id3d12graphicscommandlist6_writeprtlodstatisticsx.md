---
author: sdgmiller
title: "WritePRTLODStatisticsX (Xbox Series consoles)"
description: "Writes a PRT LOD statistics report to a memory buffer."
kindex: ID3D12GraphicsCommandList6::WritePRTLODStatisticsX
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList6::WritePRTLODStatisticsX (Xbox Series consoles)  

Writes a PRT LOD statistics report to a memory buffer. The report contains information about mip LOD sample counts and clamping for resources that have been marked for tracking by the PRT LOD hardware.

## Syntax  
  
```cpp
void WritePRTLODStatisticsX(  
         const D3D12XBOX_PRT_LOD_REPORT_DESC* pReport  
)  
```  
  
### Parameters  
  
*pReport* &nbsp;&nbsp;\_In\_  
Type: const [D3D12XBOX_PRT_LOD_REPORT_DESC](../../../structs/d3d12xbox_prt_lod_report_desc.md)* 
  
Parameters for the destination address and size of the report in graphics memory, as well as controls for whether to reset the sample counts as part of report generation.  
    
## Remarks  
  
The PRT LOD hardware will write a report to memory when this API is executed on the GPU timeline.  Based on the input size of the buffer, the hardware will automatically multiple buffer the outputs so that correct synchronization can be performed.  

The input size of the buffer must conform to the formula N * 2 KB + 64 bytes, where N is at least 2. The value of N defines the amount of multiple buffering (i.e. N of 2 is double buffered, N of 3 is triple buffered).  It is recommended to place the PRT LOD report in a graphics memory type that is designed for CPU readback, such as XALLOC_MEMTYPE_GRAPHICS_CACHEABLE or XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED.

The report consists of three components: an 8-byte header, 56 bytes of padding, and an array of 8-byte samples. The header's layout is defined by the [D3D12XBOX_PRT_LOD_REPORT_GPU_HEADER](../../../structs/d3d12xbox_prt_lod_report_gpu_header.md) struct.  Each sample is defined by the [D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE](../../../structs/d3d12xbox_prt_lod_report_gpu_sample.md) struct.

With each report write, the header is updated to reflect the location of the most recent set of 256 samples that were written.  The SampleOffset parameter in the header indicates the location, in 32-byte increments, of the first sample written by the most recent report.  For example, if SampleOffset is 2, then the first sample is located 64 bytes from the base address of the report buffer.

Each sample indicates the results captured from the marked shader resource views (using the [ID3D12Device8::SetShaderResourceViewPRTLODIndexX](../../ID3D12Device8/methods/id3d12device8_setshaderresourceviewprtlodindexx.md) API). See the [D3D12XBOX_PRT_LOD_REPORT_GPU_SAMPLE](../../../structs/d3d12xbox_prt_lod_report_gpu_sample.md) topic for more details on how to interpret the results.
  
## Requirements  
  
**Header:** d3d12_xs.h  
  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[ID3D12Device8::SetShaderResourceViewPRTLODIndexX](../../ID3D12Device8/methods/id3d12device8_setshaderresourceviewprtlodindexx.md)  
[ID3D12GraphicsCommandList6](./id3d12graphicscommandlist6_prefetchpipelinestatex.md)

  
  

