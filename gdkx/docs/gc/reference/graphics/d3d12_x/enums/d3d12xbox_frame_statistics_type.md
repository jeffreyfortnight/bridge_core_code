---
author: sdgmiller
title: "D3D12XBOX_FRAME_STATISTICS_TYPE (Xbox One family)"
description: "Specifies the types of frame statistics to be returned when GetFrameStatisticsX is called."
kindex: D3D12XBOX_FRAME_STATISTICS_TYPE
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_STATISTICS_TYPE (Xbox One family)  
  
Specifies the types of frame statistics to be returned when [GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md) is called.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_FRAME_STATISTICS_TYPE
{
    D3D12XBOX_FRAME_STATISTICS_TYPE_NONE = 0x0,
    D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_INTERVAL = 0x1,
    D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_EVENT = 0x2,
    D3D12XBOX_FRAME_STATISTICS_TYPE_RENDER = 0x100,
    D3D12XBOX_FRAME_STATISTICS_TYPE_PRESENT = 0x1000,
    D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY = 0x10000,
    D3D12XBOX_FRAME_STATISTICS_TYPE_INPUT = 0x100000,
} D3D12XBOX_FRAME_STATISTICS_TYPE;
```
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_FRAME_STATISTICS_TYPE_NONE | No statistics are specified or referenced. |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_INTERVAL | Statistics related to the interval established for the frame and included in [D3D12XBOX_FRAME_INTERVAL_STATISTICS](../structs/d3d12xbox_frame_interval_statistics.md). |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_FRAME_EVENT | Statistics related to an event for the frame and included in [D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md). |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_RENDER | Statistics related to frame rendering and included in [D3D12XBOX_RENDER_STATISTICS](../structs/d3d12xbox_render_statistics.md). |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_PRESENT | Statistics related to frame presentation and included in [D3D12XBOX_PRESENT_STATISTICS](../structs/d3d12xbox_present_statistics.md). |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_DISPLAY | Statistics related to frame display and included in [D3D12XBOX_DISPLAY_STATISTICS](../structs/d3d12xbox_display_statistics.md). |  
| D3D12XBOX_FRAME_STATISTICS_TYPE_INPUT | Statistics related to frame input and included in [D3D12XBOX_INPUT_STATISTICS](../structs/d3d12xbox_input_statistics.md). |  
  
## Remarks  
  
`D3D12XBOX_FRAME_STATISTICS_TYPE` specifies the types of frame statistics to be returned when `GetFrameStatisticsX` is called.  
To combine these flag values, use a bitwise-OR to return multiple types of statistics.  
For more information about getting frame statistics, see [GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md).

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[D3D12XBOX_FRAME_INTERVAL_STATISTICS](../structs/d3d12xbox_frame_interval_statistics.md)
[D3D12XBOX_FRAME_EVENT_STATISTICS](../structs/d3d12xbox_frame_event_statistics.md)
[D3D12XBOX_RENDER_STATISTICS](../structs/d3d12xbox_render_statistics.md)
[D3D12XBOX_PRESENT_STATISTICS](../structs/d3d12xbox_present_statistics.md)
[D3D12XBOX_DISPLAY_STATISTICS](../structs/d3d12xbox_display_statistics.md)
[D3D12XBOX_INPUT_STATISTICS](../structs/d3d12xbox_input_statistics.md)
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

