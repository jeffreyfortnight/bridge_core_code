---
author: sdgmiller
title: "D3D12_VIDEO_DECODE_REFERENCE_FRAMES (Xbox Series consoles and Xbox One family)"
description: "Describes the reference frames required for a video decode operation."
kindex: D3D12_VIDEO_DECODE_REFERENCE_FRAMES
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_DECODE_REFERENCE_FRAMES (Xbox Series consoles and Xbox One family)  

The reference frames/textures required for hardware decode of a given compressed bitstream.

## Syntax  
  
```cpp
typedef struct D3D12_VIDEO_DECODE_REFERENCE_FRAMES {  
    ID3D12Resource **ppTexture2Ds;  
    UINT *pSubresources;  
    UINT NumTexture2Ds;  
} D3D12_VIDEO_DECODE_REFERENCE_FRAMES  
```
  
### Members  
  
***ppTexture2Ds*  
Type: ID3D12Resource  
  
Pointer to an array of **ID3D12Resource** to be used as a reference frame. 
  
**pSubresources*  
Type: UINT  
  
The subresource indexes of the **ID3D12Resource** array above.
  
*NumTexture2Ds*  
Type: UINT  
  
The number of reference frame textures.
  
## Remarks  
  
Used by the [D3D12_VIDEO_DECODE_INPUT_STREAM_ARGUMENTS](./d3d12_video_decode_input_stream_arguments.md) structure.
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  


