---
author: sdgmiller
title: "D3D12XBOX_FRAME_EVENT_TYPE (Xbox One family)"
description: "Specifies the type of an event, for the purposes of frame scheduling."
kindex: D3D12XBOX_FRAME_EVENT_TYPE
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_EVENT_TYPE (Xbox One family)  

Specifies the type of an event, for the purposes of frame scheduling.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_FRAME_EVENT_TYPE
{
    D3D12XBOX_FRAME_EVENT_ORIGIN                            = 0,
    D3D12XBOX_FRAME_EVENT_DISPLAY_VBLANK                    = 1,
    D3D12XBOX_FRAME_EVENT_DISPLAY_FLIP                      = 2,
} D3D12XBOX_FRAME_EVENT_TYPE;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_FRAME_EVENT_ORIGIN | Specifies an origin event, which defines the start of a frame and is scheduled at a user-defined time offset within a frame interval. Schedule the event in a manner that ensures that the frame completes and is presented as near to its target VBLANK as possible. To minimize the overall pipeline latency throughout the lifetime of the application, continuously update the schedule of the origin event according to the feedback for frame statistics. |  
| D3D12XBOX_FRAME_EVENT_DISPLAY_VBLANK | Specifies a VBLANK event. A display VBLANK is an event established by the output device selected by [SetFrameIntervalX](../interfaces/id3d12device/methods/id3d12device_setframeintervalx.md) (*pOutputSyncTarget*). This event occurs when a VBLANK is encountered, according to the current display-refresh rate. The event might occur multiple times within a frame interval, because the interval may be defined as a multiple of the refresh rate. |  
| D3D12XBOX_FRAME_EVENT_DISPLAY_FLIP | Specifies that the display-flip event is to be raised when one or more presented planes are flipped to the display. The event might occur multiple times within a frame interval. |  

## Remarks

To throttle the stream of frame commands that the CPU sends to the GPU for rendering, call [WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md) with the *Type* parameter set to **D3D12XBOX_FRAME_EVENT_ORIGIN**.

The frame interval defines the time between the display of one frame and the next frame on the television. At some point within that interval, the title is to choose when to start the construction of the next frame and to schedule that time at an interval offset by using the ORIGIN event type. Examples: 

* A title with a period of 1 (a frame is completed from ORIGIN to presentation within a single interval), an interval of 16.6 ms (60_HZ), and the ability to produce its frames in 12 ms or less, would choose to schedule the ORIGIN at an interval offset of 16.6 - 12 = 4.6 ms (4667 microseconds). 

* A title with a period of 2 (which requires more than 1 and fewer than 2 intervals to complete), an interval of 16.6 ms, and the ability to produce its frames in 20 ms or less, would schedule the ORIGIN at an interval offset of 13.2 ms (13332 microseconds), to ensure that the frame completes just before the interval ends.

The following structure and functions use this enumeration:

* [D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md)
* [ID3D12Device::ScheduleFrameEventX](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md)
* [ID3D12Device::WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md)

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

