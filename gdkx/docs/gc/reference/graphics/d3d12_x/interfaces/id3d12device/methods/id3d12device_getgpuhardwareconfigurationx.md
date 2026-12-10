---
author: sdgmiller
title: "GetGpuHardwareConfigurationX (Xbox One family)"
description: "Gets the hardware configuration information: currently, just the GPU's clock frequency."
kindex:
- ID3D12Device::GetGpuHardwareConfigurationX
- GetGpuHardwareConfigurationX
ms.author: copritch
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::GetGpuHardwareConfigurationX (Xbox One family)  

Gets the GPU clock frequency and hardware configuration.

## Syntax  
  
```cpp
void GetGpuHardwareConfigurationX(  
         D3D12XBOX_GPU_HARDWARE_CONFIGURATION* pGpuHardwareConfiguration  
)  
```  
  
### Parameters  
  
*pGpuHardwareConfiguration* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_GPU_HARDWARE_CONFIGURATION*](../../../structs/d3d12xbox_gpu_hardware_configuration.md)  
  
A **D3D12XBOX_GPU_HARDWARE_CONFIGURATION** structure that will receive the hardware configuration information.  
  
### Return value

Type: void
  
## Remarks  
  
This API is depricated on Xbox Series X&#124;S and should be replaced with [XSystemGetDeviceType](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xsystem/functions/xsystemgetdevicetype).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[Microsoft Game Development Kit porting guide for Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/getstarted/overviews/porting-guide-for-existing-ERA)  
[Intelligent Delivery: device specifiers](https://learn.microsoft.com/gaming/gdk/_content/gc/packaging/intelligentdelivery-device)
  


