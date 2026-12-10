---
author: sdgmiller
title: "D3D12_FEATURE_VIDEO (Xbox Series consoles and Xbox One family)"
description: "Specifies a Direct3D 12 video feature or feature set to query about."
kindex: D3D12_FEATURE_VIDEO
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_VIDEO (Xbox Series consoles and Xbox One family)  

Specifies a Direct3D 12 video feature or feature set to query about. When you want to query for the level to which an adapter supports a feature, pass one of these values to [ID3D12VideoDevice::CheckFeatureSupport](https://learn.microsoft.com/windows/win32/api/d3d12video/nf-d3d12video-id3d12videodevice-checkfeaturesupport).

## Syntax  
  
```cpp
typedef enum D3D12_FEATURE_VIDEO    
{  
    D3D12_FEATURE_VIDEO_DECODE_SUPPORT = 0,  
    D3D12_FEATURE_VIDEO_DECODE_PROFILES = 1,  
    D3D12_FEATURE_VIDEO_DECODE_FORMATS = 2,  
    D3D12_FEATURE_VIDEO_DECODE_CONVERSION_SUPPORT = 3,  
    D3D12_FEATURE_VIDEO_PROCESS_SUPPORT = 5,  
    D3D12_FEATURE_VIDEO_PROCESS_MAX_INPUT_STREAMS = 6,  
    D3D12_FEATURE_VIDEO_PROCESS_REFERENCE_INFO = 7,  
    D3D12_FEATURE_VIDEO_DECODER_HEAP_SIZE = 8,  
    D3D12_FEATURE_VIDEO_PROCESSOR_SIZE = 9,  
    D3D12_FEATURE_VIDEO_DECODE_PROFILE_COUNT = 10,  
    D3D12_FEATURE_VIDEO_DECODE_FORMAT_COUNT = 11,  
    D3D12_FEATURE_VIDEO_ARCHITECTURE = 17,  
    D3D12_FEATURE_VIDEO_DECODE_HISTOGRAM = 18,  
} D3D12_FEATURE_VIDEO  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_FEATURE_VIDEO_DECODE_SUPPORT | Check if a decode profile, bitstream encryption, resolution, and format are supported. The result is a [D3D12_VIDEO_DECODE_TIER](https://learn.microsoft.com/windows/win32/api/d3d12video/ne-d3d12video-d3d12_video_decode_tier) indicating the level of support. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODE_SUPPORT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decode_support).   |  
| D3D12_FEATURE_VIDEO_DECODE_PROFILES | Retrieve the list of decode profiles supported by the adapter. Call CheckFeatureSupport specifying the feature D3D12_FEATURE_VIDEO_DECODE_PROFILE_COUNT to get the number of profiles before calling CheckFeatureSupport for the D3D12_FEATURE_VIDEO_DECODE_PROFILES feature. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODE_PROFILES](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decode_profiles).   |  
| D3D12_FEATURE_VIDEO_DECODE_FORMATS | Retrieves the list of supported decode formats for a [D3D12_VIDEO_DECODE_CONFIGURATION](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_decode_configuration). Call CheckFeatureSupport specifying the feature D3D12_FEATURE_VIDEO_DECODE_FORMAT_COUNT to get the number of profiles before calling CheckFeatureSupport for the D3D12_FEATURE_VIDEO_DECODE_PROFILES feature.The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODE_FORMATS](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decode_formats).   |  
| D3D12_FEATURE_VIDEO_DECODE_CONVERSION_SUPPORT | Check if a colorspace conversion, format conversion, and scale are supported. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODE_CONVERSION_SUPPORT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decode_conversion_support).   |  
| D3D12_FEATURE_VIDEO_PROCESS_SUPPORT | Retrieves the video processor capabilities. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_process_support).   |  
| D3D12_FEATURE_VIDEO_PROCESS_MAX_INPUT_STREAMS | Retrieves the maximum number of streams that can be enabled at the same time. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_PROCESS_MAX_INPUT_STREAMS](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_process_max_input_streams).   |  
| D3D12_FEATURE_VIDEO_PROCESS_REFERENCE_INFO | Retrieves the number of past and future frames required for a given deinterlace mode, filters, frame rate conversion, and features. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_PROCESS_REFERENCE_INFO](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_process_reference_info).   |  
| D3D12_FEATURE_VIDEO_DECODER_HEAP_SIZE | Checks the allocation size of a video decoder heap. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODER_HEAP_SIZE](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decoder_heap_size). For information on residency budgeting for heaps, see [Residency](https://learn.microsoft.com/windows/win32/direct3d12/residency).   |  
| D3D12_FEATURE_VIDEO_PROCESSOR_SIZE | Checks the allocation size of a video processor heap. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_PROCESSOR_SIZE](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_processor_size). For information on residency budgeting for heaps, see [Residency](https://learn.microsoft.com/windows/win32/direct3d12/residency).   |  
| D3D12_FEATURE_VIDEO_DECODE_PROFILE_COUNT | Retrieves the number of supported decoder profiles. The returned count is used when querying for *D3D12_FEATURE_VIDEO_DECODE_PROFILES*.   |  
| D3D12_FEATURE_VIDEO_DECODE_FORMAT_COUNT | Retrieves the number of supported decoder profiles. The returned count is used when querying for *D3D12_FEATURE_VIDEO_DECODE_FORMATS*.   |  
| D3D12_FEATURE_VIDEO_ARCHITECTURE |  Indicates if the video engine is IO coherent with the CPU.   |  
| D3D12_FEATURE_VIDEO_DECODE_HISTOGRAM | Retrieves the supported components, bin count, and counter bit depth for the a decode histogram with the specified decode profile, resolution, and format. The associated data structure is [D3D12_FEATURE_DATA_VIDEO_DECODE_HISTOGRAM](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_decode_histogram).   |  
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h  
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

