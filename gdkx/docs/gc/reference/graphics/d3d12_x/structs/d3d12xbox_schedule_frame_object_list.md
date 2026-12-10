---
author: sdgmiller
title: "D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST (Xbox One family)"
description: "Defines an ancillary set of kernel synchronization events to be signalled with an event scheduled through ID3D12Device::ScheduleFrameEventX."
kindex: D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST
ms.author: mattbron
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST (Xbox One family)  

Defines an ancillary set of kernel synchronization events to be signalled with an event scheduled through [ID3D12Device::ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md).  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST
{
    UINT Count;
    HANDLE* pObjects;
} D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST;
```
  
### Members  
  
*Count*  
Type: UINT  
  
Count of events provided in the *pObjects* list. The count must be less than or equal to 7.
  
*pObjects*  
Type: HANDLE*  
  
List of handles to ancillary event objects. The ancillary events will be signalled whenever the scheduled event with which they are associated has been encountered.
  

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12Device::ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md)
  
  
