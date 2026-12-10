---
author: sdgmiller
title: "D3D12_VIDEO_DECODE_FRAME_ARGUMENT (Xbox Series consoles and Xbox One family)"
description: "Structure to describe a video decode argument."
kindex: D3D12_VIDEO_DECODE_FRAME_ARGUMENT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_DECODE_FRAME_ARGUMENT (Xbox Series consoles and Xbox One family)  

Hardware video decode frame arguments. Refer to [D3D12_VIDEO_DECODE_FRAME_ARGUMENT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_decode_frame_argument) for more information.

## Syntax  
  
```cpp
typedef struct D3D12_VIDEO_DECODE_FRAME_ARGUMENT {  
    D3D12_VIDEO_DECODE_ARGUMENT_TYPE Type;  
    void *pData;  
    UINT Size;  
} D3D12_VIDEO_DECODE_FRAME_ARGUMENT  
```
  
### Members  
  
*Type*  
Type: D3D12_VIDEO_DECODE_ARGUMENT_TYPE  
  
Video decode argument type.
  
**pData*  
Type: void  
  
Pointer to the argument data.
  
*Size*  
Type: UINT  
  
Size of the argument data.
  
## Remarks  
  
Used by the [D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS](./d3d12_video_decode_input_stream_arguments.md) structure.
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  


