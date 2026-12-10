---
author: sdgmiller
title: "D3D12XBOX_RENDER_STATISTICS (Xbox One family)"
description: "Defines the statistics related to frame rendering."
kindex: D3D12XBOX_RENDER_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/17/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_RENDER_STATISTICS (Xbox One family)  

Defines the statistics related to frame rendering. 

## Syntax  
  
```cpp
typedef struct D3D12XBOX_RENDER_STATISTICS
{
    UINT8 PlaneIndex;
    UINT64 GPUWriteCompleteTime;
    UINT64 GPUBusyDuration;
} D3D12XBOX_RENDER_STATISTICS;
```
  
### Members  
  
*PlaneIndex*  
Type: UINT8  
  
Plane index used to present the frame. Distinct render statistics will be reported for each individual resource referenced by a [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) plane.
  
*GPUWriteCompleteTime*  
Type: UINT64  
  
Time that all writes to the swap resource completed before presentation. More specifically, the value is a *QueryPerformanceCounter*-based timestamp of the last **ResourceBarrier**  transition of the swap resource out of a writable state, made before [PresentX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_presentx.md) was called. Writable state is the *StateBefore* that contains one or more *D3D12_RESOURCE_STATE_ALL_WRITE_BITS* or the *StateAfter* that contains none of the bits.

*GPUBusyDuration*  
Type: UINT64  
  
Reports the *QueryPerformanceCounter*-based duration that the GPU was busy during the frame.


## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)  
[ID3D12Device::GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)
  
  

