---
author: sdgmiller
title: "D3D12_SHADER_CACHE_MODE"
description: "Defines constants that specify a shader cache's mode."
kindex: D3D12_SHADER_CACHE_MODE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_cache_mode.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_CACHE_MODE


Defines constants that specify a shader cache's mode.



## Syntax

```cpp
typedef enum D3D12_SHADER_CACHE_MODE
{
    D3D12_SHADER_CACHE_MODE_MEMORY = 0,
    D3D12_SHADER_CACHE_MODE_DISK = 0
} D3D12_SHADER_CACHE_MODE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_CACHE_MODE_MEMORY | Specifies that there's no backing file for this cache. All stores are discarded when the session object is destroyed.  |
| D3D12_SHADER_CACHE_MODE_DISK | Specifies that the session is backed by files on disk that persist from run to run unless cleared. For ways to clear a disk cache, see [ID3D12ShaderCacheSession::SetDeleteOnDestroy](../interfaces/id3d12shadercachesession/methods/id3d12shadercachesession_setdeleteondestroy_public.md).  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

* [ID3D12ShaderCacheSession::SetDeleteOnDestroy](../interfaces/id3d12shadercachesession/methods/id3d12shadercachesession_setdeleteondestroy_public.md)
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)
