---
author: sdgmiller
title: "DXGIX_FRAME_NOTIFICATION (Xbox Series consoles)"
description: "DXGI Frame Notification Event."
kindex: DXGIX_FRAME_NOTIFICATION
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIX_FRAME_NOTIFICATION (Xbox Series consoles)  

DXGI Frame Notification Event.

## Syntax  
  
```cpp
typedef enum DXGIX_FRAME_NOTIFICATION    
{  
    FRAME_NOTIFICATION_QUEUED = 0,  
    FRAME_NOTIFICATION_COMPLETED = 1,  
    FRAME_NOTIFICATION_FLIPPED = 2  
} DXGIX_FRAME_NOTIFICATION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| FRAME_NOTIFICATION_QUEUED | Depricated.  See Remarks.   |  
| FRAME_NOTIFICATION_COMPLETED | Depricated.  See Remarks.   |  
| FRAME_NOTIFICATION_FLIPPED | Depricated.  See Remarks.   |  
  
## Remarks  
  
This is depricated and should be replaced with [ID3D12Device::ScheduleFrameEventX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md).

See [Frame scheduling and presentation on Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/frame-scheduling-and-presentation) for more information.
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

