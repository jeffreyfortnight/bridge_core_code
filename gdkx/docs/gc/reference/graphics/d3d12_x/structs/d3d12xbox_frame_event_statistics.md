---
author: sdgmiller
title: "D3D12XBOX_FRAME_EVENT_STATISTICS (Xbox One family)"
description: "Defines statistics related to a scheduled frame event."
kindex: D3D12XBOX_FRAME_EVENT_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_EVENT_STATISTICS (Xbox One family)  

Defines the statistics related to a scheduled frame event.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_FRAME_EVENT_STATISTICS
{
    D3D12XBOX_FRAME_EVENT_TYPE EventType;
    UINT64 WaitCallTime;
    UINT64 SignalTime;
    UINT64 WaitReturnTime;
    UINT32 IntervalOffsetInMicroseconds;
    D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS SignalFlags;
    D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS StatisticsFlags;
} D3D12XBOX_FRAME_EVENT_STATISTICS;
```
  
### Members  
  
*EventType*
Type: [D3D12XBOX_FRAME_EVENT_TYPE ](../enums/d3d12xbox_frame_event_type.md) 
  
Type of the frame event.
  
*WaitCallTime*  
Type: UINT64  
  
Time that [WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md) was called on the frame for the associated event type (*QueryPerformanceCounter*-based timestamp).
  
*SignalTime*  
Type: UINT64  
  
Time that the signal for the event was issued.
  
*WaitReturnTime*  
Type: UINT64  
  
Time that [WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md) returned to the caller.
  
*IntervalOffsetInMicroseconds*  
Type: UINT32  
  
Interval offset that [ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md) established for the frame and the associated event type.
  
*SignalFlags*  
Type: [D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS](../enums/d3d12xbox_schedule_frame_event_flags.md)
  
Scheduling flags that [ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md) applied for the frame and the associated event type.

*StatisticsFlags*  
Type: [D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS](../enums/d3d12xbox_frame_event_statistics_flags.md)
  
Flags used to provide additional context on the state of the statistics reported.
  
[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md) uses this structure.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)  
[GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)
  

