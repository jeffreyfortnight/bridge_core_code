---
author: sdgmiller
title: "DXGIX_VLINECOUNTER (Xbox Series consoles)"
description: "DXGI VLINE Notification Event."
kindex: DXGIX_VLINECOUNTER
ms.author: mattbron
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# DXGIX_VLINECOUNTER (Xbox Series consoles)  

DXGI VLINE Notification Event.    

## Syntax  
  
```cpp
typedef enum DXGIX_VLINECOUNTER    
{  
    VLINECOUNTER0 = 0,  
    VLINECOUNTER1 = 1  
} DXGIX_VLINECOUNTER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| VLINECOUNTER0 | Depricated.  See Remarks.   |  
| VLINECOUNTER1 | Depricated.  See Remarks.   |  
  
## Remarks  
  
This is deprecated and should be replaced with [ID3D12Device::ScheduleFrameEventX](../../d3d12_x/interfaces/id3d12device/methods/id3d12device_scheduleframeeventx.md).

See [Frame scheduling and presentation on Xbox One](https://learn.microsoft.com/gaming/gdk/_content/gc/graphics/directx/frame-scheduling-and-presentation) for more information.
  
## Requirements  
  
**Header:** d3d12_xs.h    
**Supported Platforms**: Xbox Series consoles    
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

