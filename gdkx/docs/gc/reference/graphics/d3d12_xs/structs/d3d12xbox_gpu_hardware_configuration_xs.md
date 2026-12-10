---
author: sdgmiller
title: "D3D12XBOX_GPU_HARDWARE_CONFIGURATION (Xbox Series consoles)"
description: "Contains the GPU clock frequency and hardware configuration."
kindex: D3D12XBOX_GPU_HARDWARE_CONFIGURATION
ms.author: copritch
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_GPU_HARDWARE_CONFIGURATION (Xbox Series consoles)  

Contains the GPU clock frequency and hardware configuration.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_GPU_HARDWARE_CONFIGURATION {  
    UINT64 GpuFrequency;  
    D3D12XBOX_HARDWARE_VERSION HardwareVersion;  
} D3D12XBOX_GPU_HARDWARE_CONFIGURATION  
```
  
### Members  
  
*GpuFrequency*  
Type: UINT64  
  
The GPU clock frequency, in Hertz.  This value is deprecated on Xbox Series X&#124;S and should not be used.
  
*HardwareVersion*  
Type: [D3D12XBOX_HARDWARE_VERSION](../enums/d3d12xbox_hardware_version_xs.md)  
  
The Xbox hardware version. See **D3D12XBOX_HARDWARE_VERSION**.  This value is deprecated on Xbox Series X&#124;S and should be replaced with [XSystemGetDeviceType](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xsystem/functions/xsystemgetdevicetype).  
  
## Remarks  
  
[GetGpuHardwareConfigurationX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_getgpuhardwareconfigurationx.md) uses this structure.

This information is deprecated on Xbox Series X&#124;S and should be replaced with [XSystemGetDeviceType](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xsystem/functions/xsystemgetdevicetype).
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

