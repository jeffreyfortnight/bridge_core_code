---
author: sdgmiller
title: "D3D12_VIDEO_FIELD_TYPE (Xbox Series consoles and Xbox One family)"
description: "Specifies how a video frame is interlaced."
kindex: D3D12_VIDEO_FIELD_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_FIELD_TYPE (Xbox Series consoles and Xbox One family)  

Specifies how a video frame is interlaced.    

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_FIELD_TYPE    
{  
    D3D12_VIDEO_FIELD_TYPE_PROGRESSIVE = 0,  
    D3D12_VIDEO_FIELD_TYPE_INTERLACED_TOP_FIELD_FIRST = 1,  
    D3D12_VIDEO_FIELD_TYPE_INTERLACED_BOTTOM_FIELD_FIRST = 2,  
    D3D12_VIDEO_FIELD_TYPE_MAX_VALID = 3  
} D3D12_VIDEO_FIELD_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_FIELD_TYPE_PROGRESSIVE | The frame is progressive.   |  
| D3D12_VIDEO_FIELD_TYPE_INTERLACED_TOP_FIELD_FIRST | The frame is interlaced. The top field of each frame is displayed first.   |  
| D3D12_VIDEO_FIELD_TYPE_INTERLACED_BOTTOM_FIELD_FIRST | The frame is interlaced. The bottom field of each frame is displayed first.   |  
| D3D12_VIDEO_FIELD_TYPE_MAX_VALID | Maximum number of valid video field types.   |  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

