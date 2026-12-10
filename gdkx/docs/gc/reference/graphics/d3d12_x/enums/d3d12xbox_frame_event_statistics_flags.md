---
author: sdgmiller
title: "D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS (Xbox One family)"
description: "Specifies the status of a frame event statistics report."
kindex: D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS (Xbox One family)  
  
Specifies the status of a frame event statistics report.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS
{
    D3D12XBOX_FRAME_EVENT_STATISTICS_FLAG_NONE               = 0x0,
    D3D12XBOX_FRAME_EVENT_STATISTICS_SIGNAL_PENDING          = 0x1,
    D3D12XBOX_FRAME_EVENT_STATISTICS_INTERVAL_OFFSET_PENDING = 0x2,
} D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_FRAME_EVENT_STATISTICS_FLAG_NONE | Indicates that there's no additional context related to the statistics. All reported values are valid. |  
| D3D12XBOX_FRAME_EVENT_STATISTICS_SIGNAL_PENDING | *SignalTime* of the frame is not known yet, and its value reported in [D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md) is not valid. This might occur when [D3D12XBOX_WAIT_FRAME_EVENT_FLAG_PROCESS_TOKEN_ON_TIMEOUT](./d3d12xbox_wait_frame_event_flags.md) is specified for an origin event in [WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md). |  
| D3D12XBOX_FRAME_EVENT_STATISTICS_INTERVAL_OFFSET_PENDING | The [IntervalOffsetInMicroseconds](../interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md) of the frame is not known yet, and its value reported in [D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md) is not valid. This might occur when [D3D12XBOX_WAIT_FRAME_EVENT_FLAG_PROCESS_TOKEN_ON_TIMEOUT](./d3d12xbox_wait_frame_event_flags.md) is specified for an origin event in [WaitFrameEventX](../interfaces/id3d12device/methods/id3d12device_waitframeeventx.md). |  

## Remarks  
  
`D3D12XBOX_FRAME_EVENT_STATISTICS_FLAGS` specifies the status of a frame event statistics report.  
[D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md) uses this enumeration to provide additional context on the state of the statistics reported.  
For more information about getting frame statistics, see [ID3D12Device::GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md).

## Requirements  
  
**Header:** d3d12_x.h   
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  


