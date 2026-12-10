---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Specifies flags for video processing input streams."
kindex: D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS (Xbox Series consoles and Xbox One family)  

Specifies flags for video processing input streams.    

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS    
{  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_NONE = 0,  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_FRAME_DISCONTINUITY = 0x1,  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_FRAME_REPEAT = 0x2,  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_MAX = 0x3  
} D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_NONE | No flags specified.   |  
| D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_FRAME_DISCONTINUITY | Set this flag when not processing frames in order, such as seeking between frames.   |  
| D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_FRAME_REPEAT | Set this flag when applying video process operation to the same set of inputs.   |  
| D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAG_MAX | Maximum number of input stream flags.   |  
  
## Remarks  
  
Used by the [D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS](../structs/d3d12_video_process_input_stream_arguments.md) structure.  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

