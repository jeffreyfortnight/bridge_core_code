---
author: sdgmiller
title: "CreateShaderCacheSession (Xbox Series consoles)"
description: "Creates an object that grants access to a shader cache, potentially opening an existing cache or creating a new one."
kindex: ID3D12Device9::CreateShaderCacheSession
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12device9-createshadercachesession.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12Device9::CreateShaderCacheSession (Xbox Series consoles)  


Creates an object that grants access to a shader cache, potentially opening an existing cache or creating a new one.


## Syntax

```cpp
HRESULT CreateShaderCacheSession(
    const D3D12_SHADER_CACHE_SESSION_DESC  pDesc,
    const IID & riid,
    void  ppvSession
)
```

### Parameters
*pDesc*  
Type: const D3D12_SHADER_CACHE_SESSION_DESC *

A **D3D12_SHADER_CACHE_SESSION_DESC** structure describing the shader cache session to create.


*riid*  
Type: const IID &

The globally unique identifier (GUID) for the shader cache session interface.


*ppvSession*  
Type: void **

A pointer to a memory block that receives a pointer to the [ID3D12ShaderCacheSession](../../id3d12shadercachesession/id3d12shadercachesession_public.md) interface for the shader cache session.


### Return value
Type: HRESULT

If the function succeeds, it returns **S_OK**. Otherwise, it returns an [**HRESULT**](https://learn.microsoft.com/windows/desktop/com/structure-of-com-error-codes) [error code](https://learn.microsoft.com/windows/win32/com/com-error-codes-10).

|Return value|Description|
|-|-|
| DXGI_ERROR_ALREADY_EXISTS | You tried to create a cache with an existing identifier. See [D3D12_SHADER_CACHE_SESSION_DESC::Identifier](../../../structs/d3d12_shader_cache_session_desc_public.md). |


## Remarks

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

## See Also
* [D3D12 shader cache APIs](https://microsoft.github.io/DirectX-Specs/d3d/ShaderCache.html)
