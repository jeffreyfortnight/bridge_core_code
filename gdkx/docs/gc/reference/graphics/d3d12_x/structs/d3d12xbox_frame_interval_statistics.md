---
author: sdgmiller
title: "D3D12XBOX_FRAME_INTERVAL_STATISTICS (Xbox One family)"
description: "Defines the statistics related to the interval established for the frame."
kindex: D3D12XBOX_FRAME_INTERVAL_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_FRAME_INTERVAL_STATISTICS (Xbox One family)  

Defines the statistics related to the interval established for the frame.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_FRAME_INTERVAL_STATISTICS
{
    UINT32 LengthInMicroseconds;
    UINT32 PeriodInIntervals;
    D3D12XBOX_FRAME_INTERVAL_FLAGS Flags;
} D3D12XBOX_FRAME_INTERVAL_STATISTICS;
```
  
### Members  
  
*LengthInMicroseconds*  
Type: UINT32  
  
Length of the frame interval, in microseconds.
  
*PeriodInIntervals*  
Type: UINT32  
  
Period of the frame, in intervals. The period defines the number of intervals from the origin of the frame to the expected time of its presentation for display.
  
*Flags*  
Type: [D3D12XBOX_FRAME_INTERVAL_FLAGS](../enums/d3d12xbox_frame_interval_flags.md)cd x
  
Flags used to provide additional control over the established frame interval.
  
## Remarks

Due to the pipelined nature of updates to the frame interval, where they are applied only when the next frame presented has been flipped to the display, it might not be easy to determine the interval established for a frame. Because a frame's origin and a prior frame's flip might occur near in time in relation to one another, the order in which they occur might be ambiguous. The interval statistics are provided to reflect the values actually used by the system to schedule the frame.

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also

[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)  
[GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)
  

