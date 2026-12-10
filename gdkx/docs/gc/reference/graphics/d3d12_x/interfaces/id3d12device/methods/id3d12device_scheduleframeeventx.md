---
author: sdgmiller
title: "ScheduleFrameEventX (Xbox One family)"
description: "Schedules an event to be signaled one or more times within a frame."
kindex: ScheduleFrameEventX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::ScheduleFrameEventX (Xbox One family)  

Schedules an event to be signaled one or more times within a frame.  

## Syntax  
  
```cpp
HRESULT ScheduleFrameEventX(
        D3D12XBOX_FRAME_EVENT_TYPE Type,
        UINT IntervalOffsetInMicroseconds,
        D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST* pAncillarySignalList,
        D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS Flags)
```  
  
### Parameters  
  
*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_FRAME_EVENT_TYPE](../../../enums/d3d12xbox_frame_event_type.md)  

Type of an event to be scheduled.

*IntervalOffsetInMicroseconds* &nbsp;&nbsp;\_In\_  
Type: UINT  

Time offset at which the specified event is to be scheduled; the offset is specified as microseconds from the start of the frame interval. Scheduled offsets are supported only for events that support them, such as the origin event.

*pAncillarySignalList* &nbsp;&nbsp;\_In\_opt\_  
Type: [D3D12XBOX_SCHEDULE_FRAME_OBJECT_LIST](../../../structs/d3d12xbox_schedule_frame_object_list.md)*  

Optional list of up to seven (7) ancillary events to be signaled whenever the scheduled frame event occurs.

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAGS](../../../enums/d3d12xbox_schedule_frame_event_flags.md)  

Flags used to provide additional control over the scheduled event. [D3D12XBOX_SCHEDULE_FRAME_EVENT_FLAG_DISABLE_SIGNAL](../../../enums/d3d12xbox_schedule_frame_event_flags.md) may be used to disable a previously scheduled signal for types other than the origin, which, once established, may never be disabled.

## Return value

Type: HRESULT
  
HRESULT success or error code.

Returns E_INVALIDARG on invalid event types, interval offsets, signal lists, and flag values.

Returns E_INVALIDARG if a frame interval has not been established before scheduling of an event is attempted.

## Remarks

The [WaitFrameEventX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) method may be used to block on or poll a scheduled frame event. Events must be rescheduled with a new call to *ScheduleFrameEventX* whenever the frame interval or period has been changed through a call to [SetFrameIntervalX](./id3d12device_setframeintervalx.md).

The frame origin event is scheduled to provide fine-grained control over the start time of a frame and thereby to allow for the minimization of pipeline latency. The system attempts to synchronize firmware sampling of gamepad input with the established frame origin time in such a manner that the input data is acquired just in time for the frame start. By querying input immediately after the origin event is signaled, the application will acquire the most up-to-date stimulus information on which frame rendering will be based. The lag between user input and display will be minimized if a frame origin offset is selected as near as possible to the time of target display VBlank.

The CPU time and GPU time required to produce a frame (as well as the degree of pipelined overlap) vary over the span of the application's lifetime. In response to the frame statistics feedback, updates to the schedule of the frame origin's offset are made frequently to preserve minimal latency.

Continuously use the [GetFrameStatisticsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md) method to monitor the frame duration from the origin signal to the time of the final write to the frame-swap resources and their presentation. After this, schedule the origin event with updates to its offset so that swap resources are completed and presented as near as possible to their target display VBlank, with some margin to guard against spikes in the frame duration. The general goal is to schedule the origin offset time to be equal to the frame interval's [PeriodInIntervals](./id3d12device_setframeintervalx.md) x [LengthInMicroseconds](./id3d12device_setframeintervalx.md) - *measured_frame_duration* - *margin_for_variance*.

The origin event internally leverages the vline interrupt to accomplish its interval-offset&ndash;based scheduling, so granularity is dependent upon the current display resolution.

Beyond the frame origin, additional events may be scheduled to track VBlank and flip occurrences. Unlike the origin, however, these events are scheduled as mere notifications, with no direct control over timing. Also unlike the origin, VBlank and flip events may be signaled multiple times per frame interval.

The first call to schedule a frame event is applied immediately. Subsequent updates to scheduled events, including disablement, are pipelined with presentation in such a manner that changes made within an interval are applied when the next presented frame is flipped to the display.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


