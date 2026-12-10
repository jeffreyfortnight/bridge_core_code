---
author: sdgmiller
title: "D3D12_SHADER_CACHE_CONTROL_FLAGS (Xbox Series consoles)"
description: "Defines constants that specify shader cache control options."
kindex: D3D12_SHADER_CACHE_CONTROL_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_cache_control_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_CACHE_CONTROL_FLAGS (Xbox Series consoles)  


Defines constants that specify shader cache control options.



## Syntax

```cpp
typedef enum D3D12_SHADER_CACHE_CONTROL_FLAGS
{
    D3D12_SHADER_CACHE_CONTROL_FLAG_DISABLE = 1,
    D3D12_SHADER_CACHE_CONTROL_FLAG_ENABLE = 2,
    D3D12_SHADER_CACHE_CONTROL_FLAG_CLEAR = 4
} D3D12_SHADER_CACHE_CONTROL_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_CACHE_CONTROL_FLAG_DISABLE | Specifies that the cache shouldn't be used to look up data, and shouldn't have new data stored in it. Attempts to use/create a cache while it's disabled result in **DXGI_ERROR_NOT_CURRENTLY_AVAILABLE**.  |
| D3D12_SHADER_CACHE_CONTROL_FLAG_ENABLE | Specfies that use of the cache should be resumed.  |
| D3D12_SHADER_CACHE_CONTROL_FLAG_CLEAR | Specfies that any existing contents of the cache should be deleted.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)