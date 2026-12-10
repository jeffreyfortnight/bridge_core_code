---
author: sdgmiller
title: "ID3D12ShaderCacheSession::GetDesc"
description: "Retrieves the description used to create the cache session."
kindex: ID3D12ShaderCacheSession::GetDesc
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12shadercachesession-getdesc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12ShaderCacheSession::GetDesc


Retrieves the description used to create the cache session.


## Syntax

```cpp
D3D12_SHADER_CACHE_SESSION_DESC GetDesc(
)
```

### Parameters
### Return value
Type: D3D12_SHADER_CACHE_SESSION_DESC

A [D3D12_SHADER_CACHE_SESSION_DESC](../../../structs/d3d12_shader_cache_session_desc_public.md) structure representing the description used to create the cache session.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)
