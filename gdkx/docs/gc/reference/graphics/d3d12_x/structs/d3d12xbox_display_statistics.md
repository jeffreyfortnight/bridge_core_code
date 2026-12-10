---
author: sdgmiller
title: "D3D12XBOX_DISPLAY_STATISTICS (Xbox One family)"
description: "Defines the statistics related to frame display."
kindex: D3D12XBOX_DISPLAY_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/06/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_DISPLAY_STATISTICS (Xbox One family)  

Defines the statistics related to frame display.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_DISPLAY_STATISTICS
{
    UINT8 PlaneIndex;
    UINT64 VSyncTime;
    UINT64 FlipTime;
    FLOAT PercentScanned;
} D3D12XBOX_DISPLAY_STATISTICS;
```
  
### Members  
  
*PlaneIndex*  
Type: UINT8  
  
Plane index used in displaying the frame. Distinct display statistics are reported for each plane included in a [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) call.
  
*VSyncTime*  
Type: UINT64  
  
Time of the VSync that corresponds to, or precedes, the frame's output to the display (*QueryPerformanceCounter*-based timestamp).

*FlipTime*  
Type: UINT64  
  
Time the frame is displayed for viewing: that is, when it is flipped.

*PercentScanned*  
Type: FLOAT  
  
Percentage of the previous frame that was scanned (if any) when the driver flipped to the frame.

## Remarks

You can analyze the returned frame statistics to inform updates to the established frame throttle point, with the objective of minimizing the latency from controller input to display.

[GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md) returns this structure.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)  

