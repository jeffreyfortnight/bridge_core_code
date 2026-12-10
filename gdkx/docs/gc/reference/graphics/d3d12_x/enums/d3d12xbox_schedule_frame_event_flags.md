---
author: sdgmiller
title: "D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS (Xbox One family)"
description: "Specifies the scheduling options for ID3D12Device::ScheduleFrameEventX."
kindex: D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS
ms.author: mattbron
ms.topic: reference
edited: 07/31/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS (Xbox One family)  

Specifies the scheduling options for [ID3D12Device::ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS
{
    D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_NONE            = 0x0,
    D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_DISABLE_SIGNAL  = 0x1,
} D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_NONE | No options are specified. |  
| D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_DISABLE_SIGNAL | Disable a previously scheduled frame event. |  
  
## Remarks

A frame event that has been disabled is no longer tracked or signaled when encountered.

After the frame origin event ([D3D12XBOX_FRAME_EVENT_ORIGIN](./d3d12xbox_frame_event_type.md)) has been scheduled, it cannot be explicitly disabled.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md)
  


