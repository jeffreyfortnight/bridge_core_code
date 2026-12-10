---
author: sdgmiller
title: "D3D12XBOX_FRAME_STATISTICS (Xbox One family)"
description: "Defines a group of frame statistics."
kindex: D3D12XBOX_FRAME_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_STATISTICS (Xbox One family)  

Defines a group of frame statistics.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_FRAME_STATISTICS
{
    D3D12XBOX_FRAME_STATISTICS_TYPE Type;

    union
    {
        D3D12XBOX_FRAME_INTERVAL_STATISTICS Interval;
        D3D12XBOX_FRAME_EVENT_STATISTICS Event;
        D3D12XBOX_INPUT_STATISTICS Input;
        D3D12XBOX_RENDER_STATISTICS Render;
        D3D12XBOX_PRESENT_STATISTICS Present;
        D3D12XBOX_DISPLAY_STATISTICS Display;
    };
} D3D12XBOX_FRAME_STATISTICS;
```
  
### Members  
  
*Type*  
Type: [D3D12XBOX_FRAME_STATISTICS_TYPE](../enums/d3d12xbox_frame_statistics_type.md)  
  
Specifies the type of statistics included in the structure and the member of the union to access.
  
*Interval*  
Type: [D3D12XBOX_FRAME_INTERVAL_STATISTICS](./d3d12xbox_frame_interval_statistics.md)  
  
Statistics related to the interval established for the frame.
  
*Event*  
Type: [D3D12XBOX_FRAME_EVENT_STATISTICS](./d3d12xbox_frame_event_statistics.md)  
  
Statistics related to an event scheduled for the frame.
  
*Input*  
Type: [D3D12XBOX_INPUT_STATISTICS](./d3d12xbox_input_statistics.md)  
  
Statistics related to frame input queries.
  
*Render*  
Type: [D3D12XBOX_RENDER_STATISTICS](./d3d12xbox_render_statistics.md)  
  
Statistics related to frame rendering.
  
*Present*  
Type: [D3D12XBOX_PRESENT_STATISTICS](./d3d12xbox_present_statistics.md)  
  
Statistics related to frame presentation.
  
*Display*  
Type: [D3D12XBOX_DISPLAY_STATISTICS](./d3d12xbox_display_statistics.md)  
  
Statistics related to frame display.
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device::GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)

