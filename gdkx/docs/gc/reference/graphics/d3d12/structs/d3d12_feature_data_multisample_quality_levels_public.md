---
author: sdgmiller
title: "D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS"
description: "Describes the multi-sampling image quality levels for a given format and sample count."
kindex: D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_feature_data_multisample_quality_levels.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS


Describes the multi-sampling image quality levels for a given format and sample count.



## Syntax

```cpp
typedef struct D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS
{
    DXGI_FORMAT Format;
    UINT SampleCount;
    D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG Flags;
    UINT NumQualityLevels;
} D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS
```

### Members
*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value for the format to return info about.


*SampleCount*  
Type: UINT

The number of multi-samples per pixel to return info about.


*Flags*  
Type: D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG

Flags to control quality levels, as a bitwise-OR'd combination of [D3D12_MULTISAMPLE_QUALITY_LEVEL_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_multisample_quality_level_flags)  enumeration constants.
The resulting value specifies options for determining quality levels.


*NumQualityLevels*  
Type: UINT

The number of quality levels.


## Remarks

See [D3D12_FEATURE](../enums/d3d12_feature_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_FEATURE](../enums/d3d12_feature_public.md)
