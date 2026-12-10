---
author: sdgmiller
title: "ReportGpuHangX (Xbox One family)"
description: "Reports a hang in the GPU."
kindex:
- ID3D12Device::ReportGpuHangX
- ReportGpuHangX
ms.author: mattbron
ms.topic: reference
edited: 02/07/2023
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::ReportGpuHangX (Xbox One family)  

Reports a hang in the GPU.

This API is deprecated on Xbox Series X&#124;S. Please use [ReportGpuHaltX](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11\methods/id3d12device11_reportgpuhaltx.md) instead that provides more options to use after a GPU halt.

## Syntax  
  
```cpp
void ReportGpuHangX(  
         D3D12XBOX_REPORT_GPU_HANG_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_REPORT_GPU_HANG_FLAGS](../../../enums/d3d12xbox_report_gpu_hang_flags.md)  
  
The options used to report the GPU hang, as a bitwise-OR combination of **D3D12XBOX_REPORT_GPU_HANG_FLAGS** enumeration constants.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  

[ReportGpuHaltX](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12Device11\methods/id3d12device11_reportgpuhaltx.md)

[SetHangCallbacksX](./id3d12device_sethangcallbacksx.md) 


