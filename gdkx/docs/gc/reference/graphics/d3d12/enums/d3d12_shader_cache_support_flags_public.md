---
author: sdgmiller
title: "D3D12_SHADER_CACHE_SUPPORT_FLAGS"
description: "Describes the level of support for shader caching in the current graphics driver. (D3D12_SHADER_CACHE_SUPPORT_FLAGS)"
kindex: D3D12_SHADER_CACHE_SUPPORT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_cache_support_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_CACHE_SUPPORT_FLAGS


Describes the level of support for shader caching in the current graphics driver.



## Syntax

```cpp
typedef enum D3D12_SHADER_CACHE_SUPPORT_FLAGS
{
    D3D12_SHADER_CACHE_SUPPORT_NONE = 0,
    D3D12_SHADER_CACHE_SUPPORT_SINGLE_PSO = 1,
    D3D12_SHADER_CACHE_SUPPORT_LIBRARY = 2,
    D3D12_SHADER_CACHE_SUPPORT_AUTOMATIC_INPROC_CACHE = 4,
    D3D12_SHADER_CACHE_SUPPORT_AUTOMATIC_DISK_CACHE = 8
} D3D12_SHADER_CACHE_SUPPORT_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_CACHE_SUPPORT_NONE | Indicates that the driver does not support shader caching.  |
| D3D12_SHADER_CACHE_SUPPORT_SINGLE_PSO | Indicates that the driver supports the CachedPSO member of the [D3D12_GRAPHICS_PIPELINE_STATE_DESC](../../d3d12_x/structs/d3d12_graphics_pipeline_state_desc.md) and [D3D12_COMPUTE_PIPELINE_STATE_DESC](../structs/d3d12_compute_pipeline_state_desc_public.md) structures. This is always supported.  |
| D3D12_SHADER_CACHE_SUPPORT_LIBRARY | Indicates that the driver supports the ID3D12PipelineLibrary interface, which provides application-controlled PSO grouping and caching. This is supported by drivers targetting the Windows 10 Anniversary Update.  |
| D3D12_SHADER_CACHE_SUPPORT_AUTOMATIC_INPROC_CACHE | Indicates that the driver supports an OS-managed shader cache that stores compiled shaders in memory during the current run of the application.  |
| D3D12_SHADER_CACHE_SUPPORT_AUTOMATIC_DISK_CACHE | Indicates that the driver supports an OS-managed shader cache that stores compiled shaders on disk to accelerate future runs of the application.  |

## Remarks

This enum is used by the [D3D_FEATURE_DATA_SHADER_CACHE](../structs/d3d12_feature_data_shader_cache_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
