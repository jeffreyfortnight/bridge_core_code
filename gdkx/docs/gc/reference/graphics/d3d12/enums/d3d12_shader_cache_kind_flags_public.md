---
author: sdgmiller
title: "D3D12_SHADER_CACHE_KIND_FLAGS (Xbox Series consoles)"
description: "Defines constants that specify a kind of shader cache."
kindex: D3D12_SHADER_CACHE_KIND_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_cache_kind_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_CACHE_KIND_FLAGS (Xbox Series consoles)  


Defines constants that specify a kind of shader cache.



## Syntax

```cpp
typedef enum D3D12_SHADER_CACHE_KIND_FLAGS
{
    D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_D3D_CACHE_FOR_DRIVER = 1,
    D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_D3D_CONVERSIONS = 2,
    D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_DRIVER_MANAGED = 4,
    D3D12_SHADER_CACHE_KIND_FLAG_APPLICATION_MANAGED = 8
} D3D12_SHADER_CACHE_KIND_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_D3D_CACHE_FOR_DRIVER | Specifies a cache that's managed by Direct3D 12 to store driver compilations of application shaders.  |
| D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_D3D_CONVERSIONS | Specifies a cache that's used to store Direct3D 12's conversions of one shader type to another (for example, DXBC shaders to DXIL shaders).  |
| D3D12_SHADER_CACHE_KIND_FLAG_IMPLICIT_DRIVER_MANAGED | Specifies a cache that's managed by the driver. Operations for this cache are hints.  |
| D3D12_SHADER_CACHE_KIND_FLAG_APPLICATION_MANAGED | Specifies all shader cache sessions created by the [ID3D12Device9::CreateShaderCacheSession](../interfaces/id3d12device9/methods/id3d12device9_createshadercachesession_public.md) method. Requests to **CLEAR** with this flag apply to all currently active application cache sessions, as well as on-disk caches created without [D3D12_SHADER_CACHE_FLAG_USE_WORKING_DIR](./d3d12_shader_cache_flags_public.md).  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)

