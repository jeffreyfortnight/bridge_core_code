---
author: sdgmiller
title: "D3D12XBOX_GPU_HARDWARE_CONFIGURATION (Xbox One family)"
description: "Contains the GPU clock frequency."
kindex: D3D12XBOX_GPU_HARDWARE_CONFIGURATION
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_GPU_HARDWARE_CONFIGURATION (Xbox One family)  

Contains the GPU clock frequency and hardware configuration.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_GPU_HARDWARE_CONFIGURATION {  
    UINT64 GpuFrequency;  
    D3D12XBOX_HARDWARE_VERSION HardwareVersion;  
    UINT32 GpuCuCount;  
} D3D12XBOX_GPU_HARDWARE_CONFIGURATION  
```
  
### Members  
  
*GpuFrequency*  
Type: UINT64  
  
The GPU clock frequency, in Hertz.  
  
*HardwareVersion*  
Type: [D3D12XBOX_HARDWARE_VERSION](../enums/d3d12xbox_hardware_version.md)  
  
The Xbox hardware version. See **D3D12XBOX_HARDWARE_VERSION**.  
  
*GpuCuCount*  
Type: UINT32  
  
The number of GPU compute units (CU) available to the title.
  
## Remarks  
  
[GetGpuHardwareConfigurationX](../interfaces/id3d12device/methods/id3d12device_getgpuhardwareconfigurationx.md) uses this structure.

The *GpuFrequency* and *GpuCuCount* values are informational. Use them only to measure and calculate performance counters during development, not to control or change the behavior of the title. For example, don't use them as the criteria for determining the hardware on the which the title is running; using the **HardwareVersion** value and **GetConsoleType** API is the correct way to check for different hardware types and to control the title logic that needs to handle different hardware configurations.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

