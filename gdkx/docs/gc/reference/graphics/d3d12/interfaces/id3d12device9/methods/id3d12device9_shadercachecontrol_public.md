---
author: sdgmiller
title: "ShaderCacheControl (Xbox Series consoles)"
description: "Modifies the behavior of caches used internally by Direct3D or by the driver."
kindex: ID3D12Device9::ShaderCacheControl
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device9-shadercachecontrol.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device9::ShaderCacheControl (Xbox Series consoles)  


Modifies the behavior of caches used internally by Direct3D or by the driver. **ShaderCacheControl** may be used only in developer mode.


## Syntax

```cpp
HRESULT ShaderCacheControl(
    D3D12_SHADER_CACHE_KIND_FLAGS Kinds,
    D3D12_SHADER_CACHE_CONTROL_FLAGS Control
)
```

### Parameters
*Kinds*  
Type: D3D12_SHADER_CACHE_KIND_FLAGS

The caches to modify. Any one of these caches may or may not exist.


*Control*  
Type: D3D12_SHADER_CACHE_CONTROL_FLAGS

The way in which to modify the caches. You can't pass both **DISABLE** and **ENABLE** at the same time; and you must pass at least one flag.


### Return value
Type: HRESULT



## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)