---
author: sdgmiller
title: "D3D12XBOX_PRESENT_STATISTICS (Xbox One family)"
description: "Defines the statistics related to frame presentation."
kindex: D3D12XBOX_PRESENT_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PRESENT_STATISTICS (Xbox One family)  

Defines the statistics related to frame presentation. 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PRESENT_STATISTICS
{
    UINT8 PlaneIndex;
    UINT8 PlaneCount;
    UINT8 ViewCount;
    UINT64 PresentCallTime;
    UINT64 PresentQueueTime;
    UINT64 GPUProcessTime;
    UINT8 QueuedFrameCount;
    UINT16 PlaneSwapMask;
} D3D12XBOX_PRESENT_STATISTICS;
```
  
### Members  
  
*PlaneIndex*  
Type: UINT8  
  
Plane index used to present the frame. Distinct presentation statistics will be reported for each plane included in a [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md).
  
*PlaneCount*  
Type: UINT8  
  
Plane count used to present the frame: that is, the *PlaneCount* parameter passed to [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) for the frame.
  
*ViewCount*  
Type: UINT8  
  
View count used to present the frame: that is, the *ViewCount* parameter passed to [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) for the frame.
  
*PresentCallTime*  
Type: UINT64  
  
*QueryPerformanceCounter*-based timestamp of the [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) call in which the frame first appeared on the plane. Repeated calls that reference the frame to continue displaying it on the associated plane will not be reported.

*PresentQueueTime*  
Type: UINT64  
  
Time the frame is added to the internal present queue.

*GPUProcessTime*  
Type: UINT64  
  
Time the GPU command queue on which the [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) was made reaches the presentation command and processes it.

*QueuedFrameCount*  
Type: UINT8  
  
Indicates how backed-up or empty the present queue was when [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) was called. The value reports the time after rather than before the wait, if any.

*PlaneSwapMask*  
Type: UINT16  
  
Report of the plane resources in the presentation that differ from the resources that appear on the planes in the previous call to [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md). Values of 1 identify the planes that will be or have been flipped to the display as a result of the presentation, and values of 0 identify the planes that will continue to be displayed. The LSB in the mask corresponds to plane 0, with planes appearing in ascending order of bit significance.
  

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)  
[ID3D12Device::GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)
  
  

