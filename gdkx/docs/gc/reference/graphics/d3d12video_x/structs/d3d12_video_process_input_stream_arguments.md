---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS (Xbox Series consoles and Xbox One family)"
description: "Describes the arguments for the video processor input stream."
kindex: D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS (Xbox Series consoles and Xbox One family)  

Frame arguments for the video processor input stream.

## Syntax  
  
```cpp
typedef struct D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS {  
    D3D12_VIDEO_PROCESS_INPUT_STREAM InputStream[D3D12_VIDEO_PROCESS_STEREO_VIEWS];  
    D3D12_VIDEO_PROCESS_TRANSFORM Transform;  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS Flags;  
    D3D12_VIDEO_PROCESS_INPUT_STREAM_RATE RateInfo;  
    INT FilterLevels[D3D12_VIDEO_PROCESS_MAX_FILTERS];  
    D3D12_VIDEO_PROCESS_ALPHA_BLENDING AlphaBlending;  
} D3D12_VIDEO_PROCESS_INPUT_STREAM_ARGUMENTS  
```
  
### Members  
  
*InputStream*  
Type: D3D12_VIDEO_PROCESS_INPUT_STREAM[D3D12_VIDEO_PROCESS_STEREO_VIEWS]  
  
Specifies the input stream to be used by the video processor. Refer to [D3D12_VIDEO_PROCESS_INPUT_STREAM](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_process_input_stream_arguments) for more information.
  
*Transform*  
Type: D3D12_VIDEO_PROCESS_TRANSFORM  
  
Specifies the transformation to perform on the input stream. Refer to [D3D12_VIDEO_PROCESS_TRANSFORM](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_process_transform) for more information.
  
*Flags*  
Type: [D3D12_VIDEO_PROCESS_INPUT_STREAM_FLAGS](../enums/d3d12_video_process_input_stream_flags.md)  
  
Specify any input stream flags.
  
*RateInfo*  
Type: D3D12_VIDEO_PROCESS_INPUT_STREAM_RATE  
  
Unsupported on the Xbox.
  
*FilterLevels*  
Type: INT[D3D12_VIDEO_PROCESS_MAX_FILTERS]  
  
Unsupported on the Xbox.
  
*AlphaBlending*  
Type: D3D12_VIDEO_PROCESS_ALPHA_BLENDING  
  
Unsupported on the Xbox.  
  
## Remarks  
  
See [Media Foundation transform decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode) for more information on how to use the video processor.
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  
[Media Foundation transform decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode)
  
  

