---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_ORIENTATION (Xbox Series consoles and Xbox One family)"
description: "Specifies an orientation operation to be performed by a video processor."
kindex: D3D12_VIDEO_PROCESS_ORIENTATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_ORIENTATION (Xbox Series consoles and Xbox One family)  

Specifies an orientation operation to be performed by a video processor.    

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_ORIENTATION    
{  
    D3D12_VIDEO_PROCESS_ORIENTATION_DEFAULT = 0,  
    D3D12_VIDEO_PROCESS_ORIENTATION_FLIP_HORIZONTAL = 1,  
    D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_90 = 2,  
    D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_90_FLIP_HORIZONTAL = 3,  
    D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_180 = 4,  
    D3D12_VIDEO_PROCESS_ORIENTATION_FLIP_VERTICAL = 5,  
    D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_270 = 6,  
    D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_270_FLIP_HORIZONTAL = 7,  
    D3D12_VIDEO_PROCESS_ORIENTATION_MAX_VALID = 8  
} D3D12_VIDEO_PROCESS_ORIENTATION  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_ORIENTATION_DEFAULT | No change in orientation. 0 degrees.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_FLIP_HORIZONTAL | The image is flipped horizontally.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_90 | The image is rotated 90 degrees clockwise.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_90_FLIP_HORIZONTAL | The image is rotated 90 degrees clockwise and then flipped horizontally.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_180 | The image is rotated 180 degrees clockwise.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_FLIP_VERTICAL | The image is flipped vertically.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_270 | The image is rotated 270 degrees clockwise.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_CLOCKWISE_270_FLIP_HORIZONTAL | The image is rotated 270 degrees clockwise and then flipped horizontally.   |  
| D3D12_VIDEO_PROCESS_ORIENTATION_MAX_VALID | Maximum number of valid orientations.   |  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

