---
author: sdgmiller
title: "D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT (Xbox Series consoles and Xbox One family)"
description: "Structure to query for video processor feature support."
kindex: D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT (Xbox Series consoles and Xbox One family)  

Provides data for calls to [ID3D12VideoDevice::CheckFeatureSupport](https://learn.microsoft.com/windows/win32/api/d3d12video/nf-d3d12video-id3d12videodevice-checkfeaturesupport) when the feature specified is [D3D12_FEATURE_VIDEO_PROCESS_SUPPORT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_feature_data_video_process_support).

## Syntax  
  
```cpp
typedef struct D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT {  
    UINT NodeIndex;  
    D3D12_VIDEO_SAMPLE InputSample;  
    D3D12_VIDEO_FIELD_TYPE InputFieldType;  
    D3D12_VIDEO_FRAME_STEREO_FORMAT InputStereoFormat;  
    DXGI_RATIONAL InputFrameRate;  
    D3D12_VIDEO_FORMAT OutputFormat;  
    D3D12_VIDEO_FRAME_STEREO_FORMAT OutputStereoFormat;  
    DXGI_RATIONAL OutputFrameRate;  
    D3D12_VIDEO_PROCESS_SUPPORT_FLAGS SupportFlags;  
    D3D12_VIDEO_SCALE_SUPPORT ScaleSupport;  
    D3D12_VIDEO_PROCESS_FEATURE_FLAGS FeatureSupport;  
    D3D12_VIDEO_PROCESS_DEINTERLACE_FLAGS DeinterlaceSupport;  
    D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS AutoProcessingSupport;  
    D3D12_VIDEO_PROCESS_FILTER_FLAGS FilterSupport;  
    D3D12_VIDEO_PROCESS_FILTER_RANGE FilterRangeSupport[D3D12_VIDEO_PROCESS_MAX_FILTERS];  
} D3D12_FEATURE_DATA_VIDEO_PROCESS_SUPPORT  
```
  
### Members  
  
*NodeIndex*  
Type: UINT  
  
An integer indicating which physical adapter of the device the operation applies to, in a multi-adapter operation (0 on the Xbox).
  
*InputSample*  
Type: D3D12_VIDEO_SAMPLE  
  
Describes the width, height and the format of the video frame. Refer to [D3D12_VIDEO_SAMPLE](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_sample) for more information.
  
*InputFieldType*  
Type: [D3D12_VIDEO_FIELD_TYPE](../enums/d3d12_video_field_type.md)  
  
Specifies the interlacing type of the video frame.
  
*InputStereoFormat*  
Type: D3D12_VIDEO_FRAME_STEREO_FORMAT  
  
Unsupported on the Xbox.  
  
*InputFrameRate*  
Type: DXGI_RATIONAL  
  
Specifies the frame rate of input video stream. For more information, refer to [DXGI_RATIONAL](https://learn.microsoft.com/windows/win32/api/dxgicommon/ns-dxgicommon-dxgi_rational).
  
*OutputFormat*  
Type: D3D12_VIDEO_FORMAT  
  
Describes the format and color space of the output video stream. Refer to [D3D12_VIDEO_FORMAT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_format) for more information.
  
*OutputStereoFormat*  
Type: D3D12_VIDEO_FRAME_STEREO_FORMAT  
  
Unsupported on the Xbox.
  
*OutputFrameRate*  
Type: DXGI_RATIONAL  
  
Specifies the frame rate of output video stream. For more information, refer to [DXGI_RATIONAL](https://learn.microsoft.com/windows/win32/api/dxgicommon/ns-dxgicommon-dxgi_rational).
  
*SupportFlags*  
Type: [D3D12_VIDEO_PROCESS_SUPPORT_FLAGS](../enums/d3d12_video_process_support_flags.md)  
  
Indicates if the specified format and color space conversion is supported.  
  
*ScaleSupport*  
Type: D3D12_VIDEO_SCALE_SUPPORT  
  
Indicates video scaling options supported in the video processor. Refer to [D3D12_VIDEO_SCALE_SUPPORT](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_scale_support) for more information.
  
*FeatureSupport*  
Type: [D3D12_VIDEO_PROCESS_FEATURE_FLAGS](../enums/d3d12_video_process_feature_flags.md)  
  
Indicates support for any additional features in the video processor.
  
*DeinterlaceSupport*  
Type: D3D12_VIDEO_PROCESS_DEINTERLACE_FLAGS  
  
Indicates deinterlacing methods supported in the video processor. Refer to [D3D12_VIDEO_PROCESS_DEINTERLACE_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12video/ne-d3d12video-d3d12_video_process_deinterlace_flags) for more information.
  
*AutoProcessingSupport*  
Type: [D3D12_VIDEO_PROCESS_AUTO_PROCESSING_FLAGS](../enums/d3d12_video_process_auto_processing_flags.md)  
  
Indicates automatic color processing options supported in the video processor.
  
*FilterSupport*  
Type: [D3D12_VIDEO_PROCESS_FILTER_FLAGS](../enums/d3d12_video_process_filter_flags.md)  
  
Indicates filtering options supported in the video processor. 
  
*FilterRangeSupport*  
Type: D3D12_VIDEO_PROCESS_FILTER_RANGE[D3D12_VIDEO_PROCESS_MAX_FILTERS]  
  
Indicates filter range support in the video processor. Refer to [D3D12_VIDEO_PROCESS_FILTER_RANGE](https://learn.microsoft.com/windows/win32/api/d3d12video/ns-d3d12video-d3d12_video_process_filter_range) for more information.
  
## Remarks  
  
See [Media Foundation transform decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode) for more information on how to use the video processor (and supported conversions).
  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  
[Media Foundation transform decoding](https://learn.microsoft.com/gaming/gdk/_content/gc/system/overviews/mediafoundation-decode)
  
  

