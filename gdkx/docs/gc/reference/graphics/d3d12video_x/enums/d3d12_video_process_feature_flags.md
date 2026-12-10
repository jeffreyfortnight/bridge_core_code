---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_FEATURE_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Specifies which video processor features are supported."
kindex: D3D12_VIDEO_PROCESS_FEATURE_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_FEATURE_FLAGS (Xbox Series consoles and Xbox One family)  

Specifies the video processor features supported on the Xbox platform.

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_FEATURE_FLAGS    
{  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_NONE = 0,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_ALPHA_FILL = 0x1,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_LUMA_KEY = 0x2,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_STEREO = 0x4,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_ROTATION = 0x8,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_FLIP = 0x10,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_ALPHA_BLENDING = 0x20,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_PIXEL_ASPECT_RATIO = 0x40,  
    D3D12_VIDEO_PROCESS_FEATURE_FLAG_MASK = 0x7f  
} D3D12_VIDEO_PROCESS_FEATURE_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_NONE | No features are supported.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_ALPHA_FILL | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_LUMA_KEY | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_STEREO | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_ROTATION | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_FLIP | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_ALPHA_BLENDING | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_PIXEL_ASPECT_RATIO | Unsupported on the Xbox.   |  
| D3D12_VIDEO_PROCESS_FEATURE_FLAG_MASK | Feature flag mask.   |  
  
## Remarks  
  
This enumeration is used by the [D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT](../structs/d3d12_feature_data_video_process_support.md) structure. Refer to [D3D12_VIDEO_PROCESS_FEATURE_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12video/ne-d3d12video-d3d12_video_process_feature_flags) for more information on each flag.
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

