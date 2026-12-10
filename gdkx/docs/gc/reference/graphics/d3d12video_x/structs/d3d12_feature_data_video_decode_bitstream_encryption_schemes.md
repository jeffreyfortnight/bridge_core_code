---
author: sdgmiller
title: "D3D12_FEATURE_DATA_VIDEO_DECODE_BITSTREAM_ENCRYPTION_SCHEMES (Xbox Series consoles and Xbox One family)"
description: "Describes the DRM encryption schemes supported by the video decoder."
kindex: D3D12_FEATURE_DATA_VIDEO_DECODE_BITSTREAM_ENCRYPTION_SCHEMES
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_VIDEO_DECODE_BITSTREAM_ENCRYPTION_SCHEMES (Xbox Series consoles and Xbox One family)  

Unsupported on the Xbox.

## Syntax  
  
```cpp
typedef struct D3D12_FEATURE_DATA_VIDEO_DECODE_BITSTREAM_ENCRYPTION_SCHEMES {  
    UINT NodeIndex;  
    GUID DecodeProfile;  
    UINT EncryptionSchemeCount;  
    D3D12_BITSTREAM_ENCRYPTION_TYPE *pEncryptionSchemes;  
} D3D12_FEATURE_DATA_VIDEO_DECODE_BITSTREAM_ENCRYPTION_SCHEMES  
```
  
### Members  
  
*NodeIndex*  
Type: UINT  
  
Unsupported on the Xbox.
  
*DecodeProfile*  
Type: GUID  
  
Unsupported on the Xbox.
  
*EncryptionSchemeCount*  
Type: UINT 

Unsupported on the Xbox.
  
**pEncryptionSchemes*  
Type: D3D12_BITSTREAM_ENCRYPTION_TYPE  
  
Unsupported on the Xbox.

  
## Requirements  
  
**Header:** d3d12video_x.h and d3d12video_xs.h   
**Supported Platforms**: Xbox Series consoles  and Xbox One family   
  
## See also  
[d3d12video_x](../gc\reference\graphics\d3d12video_x/d3d12video_x_members.md)  

  
  

