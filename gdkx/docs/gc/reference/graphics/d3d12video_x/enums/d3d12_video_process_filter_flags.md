---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_FILTER_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Specifies the filtering options supported by the video processor."
kindex: D3D12_VIDEO_PROCESS_FILTER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_FILTER_FLAGS (Xbox Series consoles and Xbox One family)  

Specifies support for the image filters in the video processor.

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_FILTER_FLAGS    
{  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_NONE = 0,  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_BRIGHTNESS = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_BRIGHTNESS ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_CONTRAST = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_CONTRAST ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_HUE = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_HUE ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_SATURATION = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_SATURATION ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_NOISE_REDUCTION = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_NOISE_REDUCTION ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_EDGE_ENHANCEMENT = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_EDGE_ENHANCEMENT ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_ANAMORPHIC_SCALING = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_ANAMORPHIC_SCALING ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_STEREO_ADJUSTMENT = ( 1 < < D3D12_VIDEO_PROCESS_FILTER_STEREO_ADJUSTMENT ),  
    D3D12_VIDEO_PROCESS_FILTER_FLAG_MASK = 0xff  
} D3D12_VIDEO_PROCESS_FILTER_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_FILTER_FLAG_NONE | The video processor doesn't support any filters.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_BRIGHTNESS | The video processor can adjust the brightness level.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_CONTRAST | The video processor can adjust the contrast level.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_HUE | The video processor can adjust hue.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_SATURATION | The video processor can adjust the saturation level.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_NOISE_REDUCTION | The video processor can perform noise reduction.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_EDGE_ENHANCEMENT | The video processor can perform edge enhancement.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_ANAMORPHIC_SCALING | The video processor can perform anamorphic scaling. Anamorphic scaling can be used to stretch 4:3 content to a widescreen 16:9 aspect ratio.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_STEREO_ADJUSTMENT | For stereo 3D video, the video processor can adjust the offset between the left and right views, allowing the user to reduce potential eye strain.   |  
| D3D12_VIDEO_PROCESS_FILTER_FLAG_MASK | Filter flag mask.   |  
  
## Remarks
This enumeration is used by the [D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT](../structs/d3d12_feature_data_video_process_support.md) structure.

## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

