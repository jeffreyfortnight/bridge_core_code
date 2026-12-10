---
author: sdgmiller
title: "DXGIX_FRAME_STATISTICS (Xbox Series consoles)"
description: "Contains DXGI frame statistics."
kindex: DXGIX_FRAME_STATISTICS
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIX_FRAME_STATISTICS (Xbox Series consoles)  

Contains DXGI frame statistics.  

## Syntax  
  
```cpp
typedef struct DXGIX_FRAME_STATISTICS {  
    UINT64 CPUTimePresentCalled;  
    UINT64 CPUTimeAddedToQueue;  
    UINT32 QueueLengthAddedToQueue;  
    UINT64 CPUTimeFrameComplete;  
    UINT64 GPUTimeFrameComplete;  
    UINT64 GPUCountTitleUsed;  
    UINT64 GPUCountSystemUsed;  
    UINT64 CPUTimeVSync;  
    UINT64 GPUTimeVSync;  
    UINT64 CPUTimeFlip;  
    UINT64 GPUTimeFlip;  
    UINT64 VSyncCount;  
    FLOAT PercentScanned;  
    VOID* Cookie[2];  
} DXGIX_FRAME_STATISTICS  
```
  
### Members  
  
*CPUTimePresentCalled*  
Type: UINT64  
  
Depricated.  See Remarks.
 
*CPUTimeAddedToQueue*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*QueueLengthAddedToQueue*  
Type: UINT32  
  
Depricated.  See Remarks.  
  
*CPUTimeFrameComplete*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*GPUTimeFrameComplete*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*GPUCountTitleUsed*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*GPUCountSystemUsed*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*CPUTimeVSync*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*GPUTimeVSync*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*CPUTimeFlip*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*GPUTimeFlip*  
Type: UINT64  
  
Depricated.  See Remarks.  
  
*VSyncCount*  
Type: UINT64  
 
Depricated.  See Remarks.  
  
*PercentScanned*  
Type: FLOAT  
  
Depricated.  See Remarks.  
  
*Cookie*  
Type: VOID*[2]  
  
Depricated.  See Remarks.  
  
## Remarks  
  
This is depricated and should be replaced with [D3D12XBOX_FRAME_STATISTICS](../../d3d12_x/structs/d3d12xbox_frame_statistics.md).

See [Frame scheduling and presentation on Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/frame-scheduling-and-presentation) for more information.
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

