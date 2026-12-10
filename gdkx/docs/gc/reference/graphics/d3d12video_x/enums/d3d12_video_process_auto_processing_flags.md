---
author: sdgmiller
title: "D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS (Xbox Series consoles and Xbox One family)"
description: "Specifies the automatic processing features that a video processor can support."
kindex: D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS (Xbox Series consoles and Xbox One family)  

Specifies the automatic processing features that a video processor can support.    

## Syntax  
  
```cpp
typedef enum D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS    
{  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_NONE = 0,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_DENOISE = 0x1,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_DERINGING = 0x2,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_EDGE_ENHANCEMENT = 0x4,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_COLOR_CORRECTION = 0x8,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_FLESH_TONE_MAPPING = 0x10,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_IMAGE_STABILIZATION = 0x20,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_SUPER_RESOLUTION = 0x40,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_ANAMORPHIC_SCALING = 0x80,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_CUSTOM = 0x100,  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_MASK = 0x1ff  
} D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_NONE | No automatic processing features are supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_DENOISE | Denoise is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_DERINGING | Deringing is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_EDGE_ENHANCEMENT | Edge enhancement is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_COLOR_CORRECTION | Color correction is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_FLESH_TONE_MAPPING | Flesh tone mapping is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_IMAGE_STABILIZATION | Image stabilization is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_SUPER_RESOLUTION | Enhanced image resolution is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_ANAMORPHIC_SCALING | Anamorphic scaling is supported.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_CUSTOM | Additional processing features, not described by the other flags, are available.   |  
| D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAG_MASK | Auto processing flag mask.   |  
  
## Remarks  
  
This enumeration is used by the [D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT](../structs/d3d12_feature_data_video_process_support.md) structure.  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles and Xbox One family    
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

