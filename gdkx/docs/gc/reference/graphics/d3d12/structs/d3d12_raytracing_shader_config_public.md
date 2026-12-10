---
author: sdgmiller
title: "D3D12_RAYTRACING_SHADER_CONFIG (Xbox Series consoles)"
description: "A state subobject that represents a shader configuration."
kindex: D3D12_RAYTRACING_SHADER_CONFIG
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_shader_config.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_SHADER_CONFIG (Xbox Series consoles)  


A state subobject that represents a shader configuration.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_SHADER_CONFIG
{
    UINT MaxPayloadSizeInBytes;
    UINT MaxAttributeSizeInBytes;
} D3D12_RAYTRACING_SHADER_CONFIG
```

### Members
*MaxPayloadSizeInBytes*  
Type: UINT

The maximum storage for scalars (counted as 4 bytes each) in ray payloads in raytracing pipelines that contain this program.


*MaxAttributeSizeInBytes*  
Type: UINT

The maximum number of scalars (counted as 4 bytes each) that can be used for attributes in pipelines that contain this shader. The value cannot exceed [D3D12_RAYTRACING_MAX_ATTRIBUTE_SIZE_IN_BYTES](https://learn.microsoft.com/windows/desktop/direct3d12/constants).


## Remarks

A raytracing pipeline needs one raytracing shader configuration.  If multiple shader configurations are present, such as one in each collection to enable independent driver compilation for each one, they must all match when combined into a raytracing pipeline.
## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles