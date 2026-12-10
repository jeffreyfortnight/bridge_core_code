---
author: sdgmiller
title: "D3D12XBOX_CREATE_DEVICE_FLAGS (Xbox Series consoles)"
description: "Defines flags that are used to create a device."
kindex: D3D12XBOX_CREATE_DEVICE_FLAGS
ms.author: snene
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_CREATE_DEVICE_FLAGS (Xbox Series consoles)  

Defines flags that are used to create a device.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_CREATE_DEVICE_FLAGS    
{  
    D3D12XBOX_CREATE_DEVICE_FLAG_NONE                           = 0x00000000,
    D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR                = 0x00000001,
    D3D12XBOX_CREATE_DEVICE_FLAG_GPU_BUSY_COUNT_CP              = 0x00000002, 
    D3D12XBOX_CREATE_DEVICE_FLAG_GPU_BUSY_COUNT_SDMA            = 0x00000004, 
    D3D12XBOX_CREATE_DEVICE_FLAG_DISABLE_AUTO_DPBB              = 0x00000008, 

} D3D12XBOX_CREATE_DEVICE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_CREATE_DEVICE_FLAG_NONE | No flags are set.   |  
| D3D12XBOX_CREATE_DEVICE_FLAG_ENABLE_AUTO_HDR | Enables automatic conversion of SDR content to HDR when presenting to the display. An HDR display mode still needs to be set by calling **XDisplayTryEnableHdrMode**. If the display mode is set to SDR, the flag has no effect.   |  
| D3D12XBOX_CREATE_DEVICE_FLAG_GPU_BUSY_COUNT_CP | TBD | 
| D3D12XBOX_CREATE_DEVICE_FLAG_GPU_BUSY_COUNT_SDMA | TBD | 
| D3D12XBOX_CREATE_DEVICE_FLAG_DISABLE_AUTO_DPBB | TBD | 


## Remarks  
  
This enumeration is used in the [D3D12XBOX_CREATE_DEVICE_PARAMETERS](../structs/d3d12xbox_create_device_parameters_xs.md) structure.

## Requirements  
  
**Header:** d3d12_xs.h
**Supported Platforms**: Xbox Series consoles
  
## See also  

[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
  

