---
author: deepabh
title: "D3D12XBOX_REPORT_GPU_HALT_FLAGS (Xbox Series consoles)"
description: "Defines options to use when a GPU halt is reported"
kindex: D3D12XBOX_REPORT_GPU_HALT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# D3D12XBOX_REPORT_GPU_HALT_FLAGS (Xbox Series consoles)  

Defines options to use when a GPU halt is reported.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_REPORT_GPU_HALT_FLAGS
{  
    D3D12XBOX_REPORT_GPU_HALT_FLAG_ALL = 0x0,
    D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_TERMINATION = 0x1,
    D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_LIVE_DEBUG = 0x2,
    D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_DUMP = 0x4,
    D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_BREAK = 0x8,
} D3D12XBOX_REPORT_GPU_HALT_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_REPORT_GPU_HALT_FLAG_ALL | All the options are used after the GPU halt. This includes live debugging if shader waves are present, dump creation and title termination in the end. |  
| D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_TERMINATION | Specifies that the title should not be terminated due to the GPU halt. |  
| D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_LIVE_DEBUG | Specifies that live debugging should not be started after the GPU halt. |  
| D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_DUMP | Specifies that a dump should not be created after the GPU halt. |  

| D3D12XBOX_REPORT_GPU_HALT_FLAG_NO_BREAK | Specifies that a debugbreak is not required after the GPU halt before live debugging. |  
  
## Remarks  
  
[ReportGpuHaltX](../interfaces/ID3D12Device11/methods/id3d12device11_reportgpuhaltx.md) uses this enumeration.
  
## Requirements  
  
**Header:** d3d12_xs.h
  
**Supported platforms:** Xbox Series consoles  
  
## See also

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md) 
  

