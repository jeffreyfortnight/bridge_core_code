---
author: sdgmiller
title: "D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS (Xbox Series consoles and Xbox One family)"
description: "Describes the input arguments needed to decode a video frame."
kindex: D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS (Xbox Series consoles and Xbox One family)  

Input arguments needed for hardware accelerated decode of a compressed bitstream.

## Syntax  
  
```cpp
typedef struct D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS {  
    UINT NumFrameArguments;  
    D3D12_VIDEO_DECODE_FRAME_ARGUMENT FrameArguments[D3D12_VIDEO_DECODE_MAX_ARGUMENTS];  
    D3D12_VIDEO_DECODE_REFERENCE_FRAMES ReferenceFrames;  
    D3D12_VIDEO_DECODE_COMPRESSED_BITSTREAM CompressedBitstream;  
    ID3D12VideoDecoderHeap *pHeap;  
} D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS  
```
  
### Members  
  
*NumFrameArguments*  
Type: UINT  
  
The number of FrameArguments which are valid. 
  
*FrameArguments*  
Type: [D3D12_VIDEO_DECODE_FRAME_ARGUMENT](./d3d12_video_decode_frame_argument.md)[D3D12_VIDEO_DECODE_MAX_ARGUMENTS]  
  
The frame arguments needed to decode the current bitstream. 
  
*ReferenceFrames*  
Type: [D3D12_VIDEO_DECODE_REFERENCE_FRAMES](./d3d12_video_decode_reference_frames.md)  
  
Reference frames needed to decode the current bitstream
  
*CompressedBitstream*  
Type: D3D12_VIDEO_DECODE_COMPRESSED_BITSTREAM  
  
The compressed bitstream to be decoded. See [D3D12_VIDEO_DECODE_COMPRESSED_BITSTREAM](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_decode_compressed_bitstream) for additional information.
  
**pHeap*  
Type: ID3D12VideoDecoderHeap  
  
Pointer to the video decoder heap. See [ID3D12VideoDecoderHeap](https://learn.microsoft.com/windows/win32/api/d3d12video/nn-d3d12video-id3d12videodecoderheap) for more information.
  
## Remarks  
  
Not intended to be used directly. Please use [Media Foundation](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode) for hardware accelerated video decode.
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  
[Media Foundation transform decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode)

  
  


