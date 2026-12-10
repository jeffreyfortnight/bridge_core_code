---
author: sdgmiller
title: "D3D12XBOX_SAMPLER_FLAGS (Xbox Series consoles)"
description: "Sampler flags for creating a sampler description."
kindex: D3D12XBOX_SAMPLER_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SAMPLER_FLAGS (Xbox Series consoles)  

Sampler flags for creating a sampler description.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_SAMPLER_FLAGS  : UINT  
{  
    D3D12XBOX_SAMPLER_FLAG_NONE = 0x0000,  
    D3D12XBOX_SAMPLER_FLAG_ENABLE_UNNORMALIZED_COORDINATES = 0x0001,  
    D3D12XBOX_SAMPLER_FLAG_TRUNCATE_COORDINATES = 0x0002,  
    D3D12XBOX_SAMPLER_FLAG_TRUNCATE_COORDINATES_MC = 0x0004,  
    D3D12XBOX_SAMPLER_FLAG_ENABLE_DEGAMMA_OVERRIDE = 0x0008,  
    D3D12XBOX_SAMPLER_FLAG_DISABLE_PRECLAMP_BIAS = 0x0010,  
    D3D12XBOX_SAMPLER_FLAG_DISABLE_CUBEMAP_WRAP = 0x0020,  
    D3D12XBOX_SAMPLER_FLAG_ENABLE_POST_FILTER_LSB_CEILING = 0x0040,  
    D3D12XBOX_SAMPLER_FLAG_DISABLE_POST_FILTER_NORMALIZATION_ROUNDING = 0x0080,  
    D3D12XBOX_SAMPLER_FLAG_ENABLE_MINMIP_FILTER = 0x0100  
} D3D12XBOX_SAMPLER_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_SAMPLER_FLAG_NONE | None.   |  
| D3D12XBOX_SAMPLER_FLAG_ENABLE_UNNORMALIZED_COORDINATES | Enables non-normalized coordinates.  |  
| D3D12XBOX_SAMPLER_FLAG_TRUNCATE_COORDINATES | Truncates coordinates.  |  
| D3D12XBOX_SAMPLER_FLAG_TRUNCATE_COORDINATES_MC | Drops the 7 least significant bits of horizontal and vertical blend fractions.   |  
| D3D12XBOX_SAMPLER_FLAG_ENABLE_DEGAMMA_OVERRIDE | Enables degamma override.  |  
| D3D12XBOX_SAMPLER_FLAG_DISABLE_PRECLAMP_BIAS | Disables pre-clamp bias.  |  
| D3D12XBOX_SAMPLER_FLAG_DISABLE_CUBEMAP_WRAP | Disables cubemap wrap. |  
| D3D12XBOX_SAMPLER_FLAG_ENABLE_POST_FILTER_LSB_CEILING | Enables post-filter least-significant-bit ceiling.  |  
| D3D12XBOX_SAMPLER_FLAG_DISABLE_POST_FILTER_NORMALIZATION_ROUNDING | Disables post-filter normalization rounding. |  
| D3D12XBOX_SAMPLER_FLAG_ENABLE_MINMIP_FILTER | Enables the special MinMip map filter using the filter slopes and offsets. |  
  
## Remarks  
  
The [D3D12XBOX_SAMPLER_DESC](../../d3d12_x/structs/d3d12xbox_sampler_desc.md) structure and the [D3D12XboxInitializeDefaultComputeShaderLimits](../../d3d12_x/functions/d3d12xboxinitializedefaultcomputeshaderlimits.md) inline function use this enumeration.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

