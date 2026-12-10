---
author: sdgmiller
title: "GetFrameStatisticsX (Xbox One family)"
description: "Retrieves a set of statistics for a frame."
kindex: GetFrameStatisticsX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::GetFrameStatisticsX (Xbox One family)  

Retrieves a set of statistics for a frame.  

## Syntax  
  
```cpp
HRESULT GetFrameStatisticsX(
        D3D12XBOX_FRAME_PIPELINE_TOKEN Token,
        D3D12XBOX_FRAME_STATISTICS_TYPE TypeSet,
        UINT* pCount,
        D3D12XBOX_FRAME_STATISTICS* pStatistics)
```  
  
### Parameters  
  
*Token* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_FRAME_PIPELINE_TOKEN](../../../enums/d3d12xbox_frame_pipeline_token.md)  

Pipeline token that identifies the frame of interest.

*TypeSet* &nbsp;&nbsp;\_In\_
Type: [D3D12XBOX_FRAME_STATISTICS_TYPE](../../../enums/d3d12xbox_frame_statistics_type.md)  

Combination of type flags that identify the statistics to be retrieved.

*pCount* &nbsp;&nbsp;\_Inout\_
Type: UINT*

Pointer to a value that specifies the size, in entries, of the *pStatistics* list. On return, the value is updated to contain the number of entries written to the list.

*pStatistics* &nbsp;&nbsp;\_Out\_  
Type: [D3D12XBOX_FRAME_STATISTICS](../../../structs/d3d12xbox_frame_statistics.md)*  

Pointer to the first element in an array of frame statistics. On return, queried statistics of the specified types will be written to the array.

### Return value

Type: HRESULT
  
HRESULT success or error code.  

Returns S_OK if one or more sets of statistics of the requested types are available (and returned, subject to list space).

Returns S_FALSE if not one of the requested statistics is available yet.

Returns E_INVALIDARG on unknown frame pipeline tokens, invalid type sets, and invalid list arrangements.

## Remarks

Although statistics can be queried for any valid frame pipeline token, the runtime currently maintains a history limit of the last 17 frames. Any frame that originates more than 17 intervals in the past will have no available statistics to provide, and the statistics queried on them will return S_FALSE. Requested types will also return no statistics if their associated frame events have not yet occurred and the statistics are, therefore, not available. (An example of an associated frame event is a query that includes the specification of [D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY](../../../enums/d3d12xbox_frame_statistics_type.md) before the frame has been actually flipped to the display.)

A statistics query can return more than one entry per type included in the requested set. Examples of multiple statistics include:

* [PRESENT](../../../structs/d3d12xbox_present_statistics.md), [RENDER](../../../structs/d3d12xbox_render_statistics.md), and [DISPLAY](../../../structs/d3d12xbox_display_statistics.md) when a frame appears on multiple display planes
* [FRAME_EVENT](../../../structs/d3d12xbox_frame_event_statistics.md) [DISPLAY_VBLANK](../../../enums/d3d12xbox_frame_event_type.md) when multiple VBlank events occur over the course of the frame
* [INPUT](../../../structs/d3d12xbox_input_statistics.md) when multiple input queries are made on the frame's behalf

The statistics array provided to **GetFrameStatisticsX** should be sized accordingly. Although the method may be used to query the count of statistics available, the size might change on a subsequent call as frame events are completed and additional statistics are produced.

All frame statistics that reference time are provided in the form of CPU timestamps (that is, *QueryPerformanceCounter*), even for actions performed by the GPU. This is done to preserve a uniform expression of time in the statistics and, given the potential for multiple queue types to maintain independent clocks, to remain agnostic from the command queue execution. You can use [GetClockCalibration](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12commandqueue-getclockcalibration) to perform queue-based conversions from reported CPU timestamps into equivalent GPU timestamps.

To track pipeline latency from the frame origin to display, an application queries statistics continuously. Results serve as a feedback mechanism for informing the title about the updates to the scheduled frame-start time made by calls to [ScheduleFrameEventX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md). The objective is to schedule the origin time in such a manner that the frame completes rendering and is presented as close in time to its display flip as possible. Ideally, there should be no time wasted between frames.

1. The origin and the gamepad input query for the frame: [FRAME_EVENT_STATISTICS](../../../structs/d3d12xbox_frame_event_statistics.md)::SignalTime and [INPUT_STATISTICS](../../../structs/d3d12xbox_input_statistics.md)::QueryTime
2. The final write to the frame's swap resources, and the call to present them: [RENDER_STATISTICS](../../../structs/d3d12xbox_render_statistics.md)::FrameCompleteTime and [PRESENT_STATISTICS](../../../structs/d3d12xbox_present_statistics.md)::PresentCallTime
3. The PresentX call and the flip of the resources to the display: [PRESENT_STATISTICS](../../../structs/d3d12xbox_present_statistics.md)::PresentCallTime and [DISPLAY_STATISTICS](../../../structs/d3d12xbox_display_statistics.md)::FlipTime

The only pipeline delay should be an application-formulated margin between the [PresentX](../../id3d12commandqueue/methods/id3d12commandqueue_presentx.md) call and the flip to protect against spikes in the frame duration, which would mitigate the risk of missing target VBlank.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib  
  
**Supported platforms:** Xbox One family  
  


