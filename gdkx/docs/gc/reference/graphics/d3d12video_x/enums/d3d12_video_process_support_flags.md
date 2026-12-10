---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_SUPPORT_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Specifies whether a conversion using the video processor is supported."
kindex: D3D12_VIDEO_PROCESS_SUPPORT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_SUPPORT_FLAGS (Xbox Series consoles and Xbox One family)  

Specifies whether a video processor conversion operation is supported.

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_SUPPORT_FLAGS    
{  
    D3D12_VIDEO_PROCESS_SUPPORT_FLAG_NONE = 0,  
    D3D12_VIDEO_PROCESS_SUPPORT_FLAG_SUPPORTED = 0x1,  
    D3D12_VIDEO_PROCESS_SUPPORT_FLAG_MASK = 0x1  
} D3D12_VIDEO_PROCESS_SUPPORT_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_SUPPORT_FLAG_NONE |  Conversion is not supported.  |  
| D3D12_VIDEO_PROCESS_SUPPORT_FLAG_SUPPORTED |  Conversion is supported. |  
| D3D12_VIDEO_PROCESS_SUPPORT_FLAG_MASK | Support flag mask.  |  
  
## Remarks  
  
Refer to [D3D12_VIDEO_PROCESS_SUPPORT_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12video/ne-d3d12video-d3d12_video_process_support_flags) for more information.
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

