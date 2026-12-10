---
author: sdgmiller
title: "D3D12XBOX_INPUT_STATISTICS (Xbox One family)"
description: "Defines the statistics related to the input queries for a frame."
kindex: D3D12XBOX_INPUT_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_INPUT_STATISTICS (Xbox One family)  

Defines the statistics related to the input queries for a frame.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_INPUT_STATISTICS
{
    UINT64 Context;
    UINT64 OriginTime;
    UINT64 AvailableTime;
    UINT64 QueryTime;
} D3D12XBOX_INPUT_STATISTICS;
```
  
### Members  
  
*Context*  
Type: UINT64  
  
Input device&ndash;specific context information.
  
*OriginTime*  
Type: UINT64  
  
Time that the input was generated. *QueryPerformanceCounter*-based origin time of the stimulus.
  
*AvailableTime*  
Type: UINT64  
  
Time that the input was available to the query.
  
*QueryTime*  
Type: UINT64  
  
Time that the application returned the input in a query.
  

## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
[D3D12XBOX_FRAME_STATISTICS](./d3d12xbox_frame_statistics.md)
[ID3D12Device::GetFrameStatisticsX](../interfaces/id3d12device/methods/id3d12device_getframestatisticsx.md)
  
  

