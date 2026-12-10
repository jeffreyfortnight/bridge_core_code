---
author: sdgmiller
title: "D3D12XBOX_FRAME_INTERVAL_FLAGS (Xbox Series consoles)"
description: "Specifies the options for providing additional control over the established frame interval."
kindex:
- D3D12XBOX_FRAME_INTERVAL_FLAGS
- VRR, Frame Interval Flags
- 60FPS Plus, Frame Interval Flags
ms.author: mattbron
ms.topic: reference
edited: 07/12/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_INTERVAL_FLAGS (Xbox Series consoles)  

Specifies the options for providing additional control over the established frame interval.

## Syntax  
  
```cpp
typedef enum D3D12XBOX_FRAME_INTERVAL_FLAGS
{
    D3D12XBOX_FRAME_INTERVAL_FLAG_NONE = 0x0,
    D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS = 0x1,
} D3D12XBOX_FRAME_INTERVAL_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_FRAME_INTERVAL_FLAG_NONE | No options are specified. |
| D3D12XBOX_FRAME_INTERVAL_FLAG_60FPS_PLUS | Utilizes displays that support both 120hz and VRR and intentionally allows the VRR range to target the region between 60fps and 120fps. If the display does not support this feature, then the title will run with at 60fps. If the display does support the feature, then the title will be able to run at greater than 60fps. |  

## Remarks  
  
This enumeration is defined for the purposes of future expansion.  
  
`D3D12XBOX_FRAME_INTERVAL_FLAGS` specifies the options for providing additional control over the established frame interval.  
This enumeration specifies frame interval options for `ID3D12Device::SetFrameIntervalX`.

The following structure and function use this enumeration:

* [D3D12XBOX_FRAME_INTERVAL_STATISTICS](../../d3d12_x/structs/d3d12xbox_frame_interval_statistics.md)
* [ID3D12Device::SetFrameIntervalX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_setframeintervalx.md)

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

