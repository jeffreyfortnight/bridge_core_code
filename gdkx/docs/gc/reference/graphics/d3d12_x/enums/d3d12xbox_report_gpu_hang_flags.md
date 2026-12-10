---
author: sdgmiller
title: "D3D12XBOX_REPORT_GPU_HANG_FLAGS (Xbox One family)"
description: "Defines options to use when reporting a GPU hang."
kindex: D3D12XBOX_REPORT_GPU_HANG_FLAGS
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_REPORT_GPU_HANG_FLAGS (Xbox One family)  

Defines options to use when reporting a GPU hang.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_REPORT_GPU_HANG_FLAGS
{  
    D3D12XBOX_REPORT_GPU_HANG_FLAG_NONE = 0x0,  
    D3D12XBOX_REPORT_GPU_HANG_FLAG_DO_NOT_REBOOT = 0x1,  
} D3D12XBOX_REPORT_GPU_HANG_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_REPORT_GPU_HANG_FLAG_NONE | No flags. |  
| D3D12XBOX_REPORT_GPU_HANG_FLAG_DO_NOT_REBOOT | Specifies that the console should not be rebooted due to the GPU hang. |  
  
## Remarks  
  
[ReportGpuHangX](../interfaces/id3d12device/methods/id3d12device_reportgpuhangx.md) uses this enumeration.
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  

