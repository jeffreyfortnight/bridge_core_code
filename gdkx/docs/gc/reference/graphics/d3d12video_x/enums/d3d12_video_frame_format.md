---
author: sdgmiller
title: "D3D12_VIDEO_FRAME_FORMAT (Xbox Series consoles and Xbox One family)"
description: "Specifies the format of the video frame."
kindex: D3D12_VIDEO_FRAME_FORMAT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_FRAME_FORMAT (Xbox Series consoles and Xbox One family)  

Specifies the video frame format.

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_FRAME_FORMAT    
{  
    D3D12_VIDEO_FRAME_FORMAT_PROGRESSIVE = 0,  
    D3D12_VIDEO_FRAME_FORMAT_INTERLACED_TOP_FIELD_FIRST = 1,  
    D3D12_VIDEO_FRAME_FORMAT_INTERLACED_BOTTOM_FIELD_FIRST = 2,  
} D3D12_VIDEO_FRAME_FORMAT  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_FRAME_FORMAT_PROGRESSIVE | The frame format is progressive. This is the only supported format on the Xbox.   |  
| D3D12_VIDEO_FRAME_FORMAT_INTERLACED_TOP_FIELD_FIRST | Unsupported on Xbox.   |  
| D3D12_VIDEO_FRAME_FORMAT_INTERLACED_BOTTOM_FIELD_FIRST | Unsupported on Xbox.   |  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

